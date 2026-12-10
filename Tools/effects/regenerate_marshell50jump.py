"""Regenerate the experimental Marshell50Jump C transcription and exact tables.

Run explicitly from a checkout with LLVM and Unicorn available. This overwrites
only Effects/custom/marshell50jump/{marshell50jump.c,stock_tables.h,effect.json}.
The transcription keeps the stock floating-point calculation order. The FIR
history and accumulation use hand-written C in marshell50jump_dsp.h.
"""
import sys,re,struct,subprocess,json,tempfile,hashlib
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent));import emulate as em
root=Path(__file__).resolve().parents[2]
stock_path=root/'Effects/stock/AMP/19_Marshell50Jump.bin'
b=stock_path.read_bytes()
out=root/'Effects/custom/marshell50jump';out.mkdir(exist_ok=True)
if hashlib.sha256(b).hexdigest() != 'eed9e9fe7d602aa26a5c05b0f80dbf2327bfda8c5dcadc2faa2947b6fe5bc558':
    raise SystemExit('Stock binary changed; re-analyze before regenerating.')
_scratch=tempfile.TemporaryDirectory()
elf=Path(_scratch.name)/'stock.elf'
subprocess.run([em.be.tool('llvm-objcopy'),'-I','binary','-O','elf32-littlearm',
                '--rename-section','.data=.text,alloc,load,code,readonly',
                stock_path.name,str(elf)],cwd=stock_path.parent,check=True)
def dis(start,end):
 t=subprocess.check_output([em.be.tool('llvm-objdump'),'-D','--triple=thumbv7em-none-eabi','--mattr=+fp-armv8','--adjust-vma=0x30000',f'--start-address={start-0x30000}',f'--stop-address={end-0x30000}',str(elf)],text=True)
 rows=[]
 for l in t.splitlines():
  m=re.match(r'\s*([0-9a-f]+):\s+(?:[0-9a-f]{4} ?)+\s+\t(\S+)\s*(.*)',l)
  if m: rows.append((int(m[1],16),m[2],m[3].split('@')[0].strip()))
 return rows
rows=sum([dis(a,z) for a,z in [(0x3162c,0x31a38),(0x31aa8,0x31ea8),(0x31ee4,0x3235e),(0x32384,0x323d4)]],[])
# The stock AMP table gives these controls max=100 in the UI. The MCU
# translates that to 0..255 on the DSP wire. Preserve each load's timing,
# including the separate live Presence refresh, but bound the value.
knob_loads = {0x3163a: 0, 0x3166c: 1, 0x3167a: 2,
              0x31690: 3, 0x3169e: 4, 0x316b0: 5}
# Literal-pool addresses are read from the instruction encoding, not disassembler symbols.
def literal(addr):
 w=struct.unpack_from('<I',b,addr-0x30000)[0]
 if 0x2001b400<=w<0x2001cc00:return f'(uintptr_t)((uint8_t*)state+{w-0x2001b400})'
 if 0x3271c<=w<0x33140:return f'(uintptr_t)((const uint8_t*)stock_constants+{w-0x3271c})'
 return f'0x{w:08x}u'
def fword(addr):return struct.unpack_from('<f',b,addr-0x30000)[0].hex()+'f'
def argsplit(x):return re.split(r',\s*(?![^\[]*\])',x)
def val(x):
 x=x.strip()
 if x.startswith('#'):return x[1:]
 if ', lsl #' in x:
  a,k=x.split(', lsl #');return f'({a} << {k})'
 return x
conds={'eq':'z','ne':'!z','ge':'n==v','lt':'n!=v','gt':'!z && n==v','le':'z || n!=v','hs':'c','cs':'c','lo':'!c','cc':'!c','hi':'c && !z','ls':'!c || z','mi':'n','pl':'!n','vs':'v','vc':'!v'}
ops={'push','pop','sub','subs','add','adds','ldr','ldrh','ldrb','str','mov','movs','cmp','b','bl','vpush','vpop','vldr','vstr','vmov','vmul','vnmul','vadd','vsub','vmla','vmls','vdiv','vneg','vcvt','vcmp','vcmpe','vmrs','vstmia','nop','bx'}
def translate(rows,process):
 result=[]; it=[]
 for a,op,arg in rows:
  if process and (a<0x3163a or a in (0x31634,0x31638)):continue
  if process and 0x318ea<=a<0x31984:
   if a==0x318ea:result.append('L318ea: state[64/4]=state[60/4]; update_presence(knob[1]); goto L31984;')
   continue
  if process and a in (0x31654, 0x31844):
   register, argument = {0x31654: ('r11', 'on'), 0x31844: ('r0', 'data')}[a]
   result.append(f'    {register} = (uintptr_t){argument};')
   continue
  if process and a in (0x316c4, 0x316ca, 0x323c8, 0x323ce):
   continue
  if process and 0x31e1c <= a < 0x31e7c:
   if a == 0x31e1c:
    result.append('    s18 = fir_push(&fir_input, (const float *)(sp + 48));')
   continue
  if process and 0x3206a <= a < 0x320c8:
   if a == 0x3206a:
    result.append('    s29 = fir_push(&fir_output, (const float *)(sp + 8));')
   continue
  label=f'L{a:x}: '
  if op.startswith('it'):
   result.append(label+';');continue
  bits=op.split('.');mn=bits[0];suffix=bits[1:];cond=None
  if mn not in ops and not mn.startswith('vsel'):
   if mn[-2:] in conds and mn[:-2] in ops:cond=conds[mn[-2:]];mn=mn[:-2]
  x=argsplit(arg);line=''
  if mn in ('vpush','push','vpop','nop'):line=';'
  elif mn in ('pop','bx'):line='return;'
  elif mn in ('ldr','ldrh','ldrb','str','vldr','vstr'):
   m=re.match(r'\[(\w+)(?:, #(-?(?:0x[0-9a-f]+|\d+)))?\]',x[1]); assert m,(a,op,arg)
   base,off=m[1],int(m[2] or '0',0)
   if process and a in knob_loads:
    index = knob_loads[a]
    if mn != 'ldrh' or base != 'r2' or off != index * 2:
     raise ValueError(f'Expected knob {index} load at {a:#x}')
    line=f'{x[0]} = ampero_bound_knob8(knob[{index}]);'
   elif base=='pc':
    at=((a+4)&~3)+off
    rhs=fword(at) if mn=='vldr' else literal(at)
    line=f'{x[0]} = {rhs};'
   else:
    typ={'ldrh':'uint16_t','ldrb':'uint8_t','ldr':'uintptr_t','str':'uintptr_t','vldr':'float','vstr':'float'}[mn]
    mem=f'*({typ}*)({base} + ({off}))'
    line=f'{mem} = {x[0]};' if mn in ('str','vstr') else f'{x[0]} = {mem};'
  elif mn=='vmov':
   if x[1].startswith('#'): rhs=val(x[1])+'f' if '.' in val(x[1]) else val(x[1])+'.0f'
   elif x[0].startswith('s') and x[1].startswith('r'):rhs=f'from_bits({x[1]})'
   elif x[0].startswith('r') and x[1].startswith('s'):rhs=f'to_bits({x[1]})'
   else:rhs=x[1]
   line=f'{x[0]} = {rhs};'
  elif mn in ('vmul','vnmul','vadd','vsub','vdiv'):
   oper={'vmul':'*','vnmul':'*','vadd':'+','vsub':'-','vdiv':'/'}[mn]
   line=f'{x[0]} = '+('-' if mn=='vnmul' else '')+f'({x[1]} {oper} {x[2]});'
  elif mn in ('vmla','vmls'):line=f'{x[0]} = {x[0]} '+('+' if mn=='vmla' else '-')+f' ({x[1]} * {x[2]});'
  elif mn=='vneg':line=f'{x[0]} = -{x[1]};'
  elif mn.startswith('vsel'):
   line=f'{x[0]} = ({conds[mn[-2:]].replace("n","fn").replace("v","fv").replace("z","fz")}) ? {x[1]} : {x[2]};'
  elif mn=='vcvt':line=f'{x[0]} = (float)to_bits({x[1]});'
  elif mn in ('vcmp','vcmpe'):
   rhs='0.0f' if x[1]=='#0' else x[1]
   line=f'fn=({x[0]} < {rhs}); fz=({x[0]} == {rhs}); fc=({x[0]} >= {rhs}); fv=0;'
  elif mn=='vmrs':line='n=fn; z=fz; c=fc; v=fv;'
  elif mn in ('mov','movs'):line=f'{x[0]} = {val(x[1])};'+(f' z=({x[0]}==0); n=((int32_t){x[0]}<0);' if mn=='movs' else '')
  elif mn in ('add','adds','sub','subs'):
   dest=x[0];left=x[1] if len(x)>2 else dest;right=val(', '.join(x[2:]) if len(x)>2 else x[1]);oper='+' if mn.startswith('add') else '-'
   if mn.endswith('s'):line=f'flags_{"add" if oper=="+" else "sub"}({left}, {right}, &n,&z,&c,&v); '
   line+=f'{dest} = {left} {oper} {right};'
  elif mn=='cmp':line=f'flags_sub({x[0]}, {val(x[1])}, &n,&z,&c,&v);'
  elif mn=='b':line=f'goto L{int(x[0].split()[0],16):x};'
  elif mn=='bl':
   target=int(x[0].split()[0],16)
   if target==0x30418:line='s0=stock_exp(s0);'
   elif target==0x323d8:line='update_tone();'
   else:raise Exception(('call',hex(a),hex(target)))
  elif mn=='vstmia':
   line=f'*(float*){x[0].rstrip("!")} = {x[1].strip("{}")}; {x[0].rstrip("!")} += 4;'
  else:raise Exception((hex(a),op,arg,x))
  if cond:line=f'if ({cond}) {{ {line} }}'
  result.append(label+line+f' /* 0x{a:05x}: {op} {arg} */')
 return '\n'.join(result)
# Capture only immutable initialization coefficients; knobs and tone/presence are recomputed in C.
e=em.EffectEmulator(b,'AMP');e.init([0]*6)
initial=bytes(e.m.mem_read(0x2001b400,0x488))
presence=[]
for k in range(256):
 e.init([0,k,0,0,0,0]);presence.extend(struct.unpack('<6f',e.m.mem_read(0x2001b640,24)))
def arr(name,data):
 return 'static const float '+name+'[] = {\n'+ '\n'.join('    '+', '.join(v.hex()+'f' for v in data[i:i+4])+',' for i in range(0,len(data),4))+'\n};\n'
consts=struct.unpack('<'+str((0x33140-0x3271c)//4)+'f',b[0x271c:0x3140])
header='''/* Exact binary32 constants from AMP/19_Marshell50Jump.bin.\n * Initial coefficients evaluated with the stock initializer under Unicorn. */\n'''+arr('stock_constants',consts)+arr('initial_state',struct.unpack('<210f',initial[:0x348]))+arr('presence_coefficients',presence)
(out/'stock_tables.h').write_text(header)
pre='''/* Marshell50Jump: C transcription with Cortex-M7 optimizations.\n * Address comments refer to stock ITCM instructions, not callable firmware.\n * No FMA, reassociation, or fast-math. See ANALYSIS.md for limitations. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "stock_tables.h"
#include "marshell50jump_dsp.h"
static float state[0x348 / sizeof(float)];
static inline uint32_t to_bits(float x) { union { float f; uint32_t u; } v={.f=x}; return v.u; }
static inline float from_bits(uint32_t x) { union { float f; uint32_t u; } v={.u=x}; return v.f; }
static inline void flags_sub(uint32_t a,uint32_t b,int*n,int*z,int*c,int*v) {uint32_t r=a-b;*n=(int32_t)r<0;*z=r==0;*c=a>=b;*v=((a^b)&(a^r))>>31;}
static inline void flags_add(uint32_t a,uint32_t b,int*n,int*z,int*c,int*v) {uint32_t r=a+b;*n=(int32_t)r<0;*z=r==0;*c=r<a;*v=(~(a^b)&(a^r))>>31;}
static void update_presence(uint16_t value) {
    unsigned k = ampero_bound_knob8(value);
    for(unsigned i=0;i<6;i++) state[(0x240/4)+i]=presence_coefficients[k*6+i];
}
'''
# expf normal path, input restricted by the stock waveshaper to [-15,0].
exp='''static float stock_exp(float x) {
    uint32_t bits=to_bits(x);
    if ((bits << 1) < 0x67000000u) return 1.0f;
    float y=x*'''+fword(0x305c8)+''';
    y=(bits & 0x80000000u ? -0.5f : 0.5f)+y;
    int n=(int)y;
    float nf=(float)n;
    x=x-nf*'''+fword(0x305cc)+''';
    x=x-nf*'''+fword(0x305d0)+''';
    float p='''+fword(0x305d8)+'''+x*'''+fword(0x305d4)+''';
    p='''+fword(0x305dc)+'''+x*p;
    p='''+fword(0x305e0)+'''+x*p;
    p=p*x;
    unsigned i=(unsigned)n & 3;
    float q=stock_constants[(0x32fe0-0x3271c)/4+i]+stock_constants[(0x32ff0-0x3271c)/4+i]*p;
    q=q+stock_constants[(0x32fd0-0x3271c)/4+i];
    int exponent=n>>2;
    float scale=from_bits((uint32_t)('''+fword(0x305f4)+'''+(float)exponent*8388608.0f));
    return scale*q;
}
'''
def regs():return 'uintptr_t '+','.join(f'r{i}=0' for i in range(13))+',sp=0;\nfloat '+','.join(f's{i}=0' for i in range(32))+';\nint n=0,z=0,c=0,v=0,fn=0,fz=0,fc=0,fv=0;\n'
tone='static void update_tone(void) {\n'+regs()+translate(dis(0x323d8,0x32592),False)+'\n}\n'
init='''static void init(uint16_t *knob, uint16_t *tap) {
    (void)tap;
    memcpy(state, initial_state, sizeof state);
    fir_reset(&fir_input);
    fir_reset(&fir_output);
    float gain=stock_constants[(0x32b1c-0x3271c)/4+ampero_bound_knob8(knob[0])];
    state[24/4]=gain*0.5f; state[32/4]=gain;
    state[64/4]=stock_constants[ampero_bound_knob8(knob[1])];
    state[72/4]=(float)ampero_bound_knob8(knob[2])*stock_constants[(0x32f1c-0x3271c)/4];
    state[40/4]=stock_constants[ampero_bound_knob8(knob[3])];
    state[48/4]=(float)ampero_bound_knob8(knob[4])*stock_constants[(0x32f1c-0x3271c)/4];
    state[56/4]=(float)ampero_bound_knob8(knob[5])*stock_constants[(0x32f1c-0x3271c)/4];
    state[108/4]=state[24/4]*'''+fword(0x31418)+''';
    state[112/4]=state[24/4]*'''+fword(0x3141c)+''';
    state[0x17c/4]=gain*'''+fword(0x31434)+''';
    state[0x180/4]=gain*'''+fword(0x31438)+''';
    state[0x184/4]=gain*'''+fword(0x3143c)+''';
    update_tone(); update_presence(knob[1]);
}
'''
proc='''static void process(float *data,uint16_t count,volatile uint16_t *knob,uint8_t *bypass,uint8_t *on,uint16_t *tap,uint16_t *ext) {
    (void)bypass;(void)tap;(void)ext;
'''+regs()+'''    float scratch[22];
    sp = (uintptr_t)scratch;
    r0=(uintptr_t)data; r1=count; r10=count;
    flags_sub(count,0,&n,&z,&c,&v);
'''+translate(rows,True)+'\n}\nAMPERO_EFFECT(init,process);\n'
(out/'marshell50jump.c').write_text(pre+exp+tone+init+proc)
(out/'effect.json').write_text(json.dumps({'name':'Marshell50Jump','groups':['AMP'],'sources':['marshell50jump.c'],'rewrite_of':'AMP/19_Marshell50Jump.bin','params':[{'name':n,'max':100,'default':v} for n,v in zip(['Gain','Presence','Output','Bass','Middle','Treble'],[75,50,50,50,50,50])]},indent=2)+'\n')
print('generated',out)
_scratch.cleanup()
