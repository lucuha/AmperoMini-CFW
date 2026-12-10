/* Marshell50Jump: C transcription with Cortex-M7 optimizations.
 * Address comments refer to stock ITCM instructions, not callable firmware.
 * No FMA, reassociation, or fast-math. See ANALYSIS.md for limitations. */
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
static float stock_exp(float x) {
    uint32_t bits=to_bits(x);
    if ((bits << 1) < 0x67000000u) return 1.0f;
    float y=x*0x1.7154760000000p+2f;
    y=(bits & 0x80000000u ? -0.5f : 0.5f)+y;
    int n=(int)y;
    float nf=(float)n;
    x=x-nf*0x1.62e0000000000p-3f;
    x=x-nf*0x1.0bfbe80000000p-17f;
    float p=0x1.5576240000000p-3f+x*0x1.5576240000000p-5f;
    p=0x1.fffffe0000000p-2f+x*p;
    p=0x1.fffffe0000000p-1f+x*p;
    p=p*x;
    unsigned i=(unsigned)n & 3;
    float q=stock_constants[(0x32fe0-0x3271c)/4+i]+stock_constants[(0x32ff0-0x3271c)/4+i]*p;
    q=q+stock_constants[(0x32fd0-0x3271c)/4+i];
    int exponent=n>>2;
    float scale=from_bits((uint32_t)(0x1.fc00000000000p+29f+(float)exponent*8388608.0f));
    return scale*q;
}
static void update_tone(void) {
uintptr_t r0=0,r1=0,r2=0,r3=0,r4=0,r5=0,r6=0,r7=0,r8=0,r9=0,r10=0,r11=0,r12=0,sp=0;
float s0=0,s1=0,s2=0,s3=0,s4=0,s5=0,s6=0,s7=0,s8=0,s9=0,s10=0,s11=0,s12=0,s13=0,s14=0,s15=0,s16=0,s17=0,s18=0,s19=0,s20=0,s21=0,s22=0,s23=0,s24=0,s25=0,s26=0,s27=0,s28=0,s29=0,s30=0,s31=0;
int n=0,z=0,c=0,v=0,fn=0,fz=0,fc=0,fv=0;
L323d8: ; /* 0x323d8: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
L323dc: s1 = 0x1.3333340000000p-4f; /* 0x323dc: vldr s1, [pc, #436] */
L323e0: s5 = 0x1.5ca20c0000000p-6f; /* 0x323e0: vldr s5, [pc, #436] */
L323e4: s7 = 0x1.2a33100000000p-6f; /* 0x323e4: vldr s7, [pc, #436] */
L323e8: s2 = 0x1.fc18c60000000p-5f; /* 0x323e8: vldr s2, [pc, #436] */
L323ec: s17 = 0x1.84dbc80000000p-6f; /* 0x323ec: vldr s17, [pc, #436] */
L323f0: s19 = 0x1.10899a0000000p-4f; /* 0x323f0: vldr s19, [pc, #436] */
L323f4: s22 = 0x1.3ae6e60000000p-6f; /* 0x323f4: vldr s22, [pc, #436] */
L323f8: s18 = 0x1.aa9e7a0000000p-6f; /* 0x323f8: vldr s18, [pc, #436] */
L323fc: s20 = 0x1.37638c0000000p-4f; /* 0x323fc: vldr s20, [pc, #436] */
L32400: s21 = 0x1.2ef1fc0000000p-4f; /* 0x32400: vldr s21, [pc, #436] */
L32404: s23 = 0x1.88d8360000000p-6f; /* 0x32404: vldr s23, [pc, #436] */
L32408: s11 = 0x1.dd4e460000000p-1f; /* 0x32408: vldr s11, [pc, #436] */
L3240c: s13 = 0x1.52dda40000000p+1f; /* 0x3240c: vldr s13, [pc, #436] */
L32410: s15 = 0x1.3fc0980000000p+1f; /* 0x32410: vldr s15, [pc, #436] */
L32414: s16 = 0x1.90da100000000p-1f; /* 0x32414: vldr s16, [pc, #436] */
L32418: s14 = 3.000000e+00f; /* 0x32418: vmov.f32 s14, #3.000000e+00 */
L3241c: s24 = 0x1.1e263e0000000p+0f; /* 0x3241c: vldr s24, [pc, #432] */
L32420: s3 = 0x1.6458b00000000p-7f; /* 0x32420: vldr s3, [pc, #432] */
L32424: s27 = 0x1.70ece20000000p+1f; /* 0x32424: vldr s27, [pc, #432] */
L32428: s4 = 0x1.b965bc0000000p-9f; /* 0x32428: vldr s4, [pc, #432] */
L3242c: s25 = 0x1.e21e540000000p-9f; /* 0x3242c: vldr s25, [pc, #432] */
L32430: s26 = 0x1.8eae420000000p+1f; /* 0x32430: vldr s26, [pc, #432] */
L32434: s28 = 0x1.5a2a840000000p-7f; /* 0x32434: vldr s28, [pc, #432] */
L32438: s29 = 0x1.c546ee0000000p-1f; /* 0x32438: vldr s29, [pc, #432] */
L3243c: s12 = 0x1.99999a0000000p-6f; /* 0x3243c: vldr s12, [pc, #432] */
L32440: s6 = 0x1.7dd83e0000000p-6f; /* 0x32440: vldr s6, [pc, #432] */
L32444: s8 = 0x1.0f17b80000000p-4f; /* 0x32444: vldr s8, [pc, #432] */
L32448: s9 = 0x1.ff9a900000000p-5f; /* 0x32448: vldr s9, [pc, #432] */
L3244c: s30 = 0x1.40ae700000000p-6f; /* 0x3244c: vldr s30, [pc, #432] */
L32450: s31 = 0x1.16e8080000000p-11f; /* 0x32450: vldr s31, [pc, #432] */
L32454: r0 = (uintptr_t)((uint8_t*)state+0); /* 0x32454: ldr r0, [pc, #0x1b0] */
L32456: s0 = *(float*)(r0 + (48)); /* 0x32456: vldr s0, [r0, #48] */
L3245a: s10 = (s0 * s1); /* 0x3245a: vmul.f32 s10, s0, s1 */
L3245e: s1 = *(float*)(r0 + (40)); /* 0x3245e: vldr s1, [r0, #40] */
L32462: s3 = (s0 * s3); /* 0x32462: vmul.f32 s3, s0, s3 */
L32466: s2 = (s0 * s2); /* 0x32466: vmul.f32 s2, s0, s2 */
L3246a: s24 = (s1 * s24); /* 0x3246a: vmul.f32 s24, s1, s24 */
L3246e: s27 = (s1 * s27); /* 0x3246e: vmul.f32 s27, s1, s27 */
L32472: s3 = s3 - (s1 * s26); /* 0x32472: vmls.f32 s3, s1, s26 */
L32476: s2 = s2 - (s1 * s5); /* 0x32476: vmls.f32 s2, s1, s5 */
L3247a: s24 = s24 - (s0 * s25); /* 0x3247a: vmls.f32 s24, s0, s25 */
L3247e: s25 = *(float*)(r0 + (56)); /* 0x3247e: vldr s25, [r0, #56] */
L32482: s27 = s27 - (s0 * s28); /* 0x32482: vmls.f32 s27, s0, s28 */
L32486: s4 = (s0 * s4); /* 0x32486: vmul.f32 s4, s0, s4 */
L3248a: s26 = (s10 * s25); /* 0x3248a: vmul.f32 s26, s10, s25 */
L3248e: s11 = (s1 * s11); /* 0x3248e: vmul.f32 s11, s1, s11 */
L32492: s2 = s2 + (s25 * s21); /* 0x32492: vmla.f32 s2, s25, s21 */
L32496: s4 = s4 - (s1 * s29); /* 0x32496: vmls.f32 s4, s1, s29 */
L3249a: s26 = s26 - (s0 * s19); /* 0x3249a: vmls.f32 s26, s0, s19 */
L3249e: s19 = (s1 * s7); /* 0x3249e: vmul.f32 s19, s1, s7 */
L324a2: s24 = s24 + (s11 * s0); /* 0x324a2: vmla.f32 s24, s11, s0 */
L324a6: s14 = (s1 * s14); /* 0x324a6: vmul.f32 s14, s1, s14 */
L324aa: s12 = (s0 * s12); /* 0x324aa: vmul.f32 s12, s0, s12 */
L324ae: s19 = s19 - (s0 * s22); /* 0x324ae: vmls.f32 s19, s0, s22 */
L324b2: s26 = s26 - (s25 * s20); /* 0x324b2: vmls.f32 s26, s25, s20 */
L324b6: s20 = (s1 * s5); /* 0x324b6: vmul.f32 s20, s1, s5 */
L324ba: s5 = (s1 * s13); /* 0x324ba: vmul.f32 s5, s1, s13 */
L324be: s13 = (s1 * s15); /* 0x324be: vmul.f32 s13, s1, s15 */
L324c2: s15 = (s1 * s16); /* 0x324c2: vmul.f32 s15, s1, s16 */
L324c6: s20 = s20 + (s0 * s17); /* 0x324c6: vmla.f32 s20, s0, s17 */
L324ca: s26 = s26 - (s5 * s0); /* 0x324ca: vmls.f32 s26, s5, s0 */
L324ce: s3 = s3 - (s5 * s0); /* 0x324ce: vmls.f32 s3, s5, s0 */
L324d2: s19 = s19 - (s25 * s23); /* 0x324d2: vmls.f32 s19, s25, s23 */
L324d6: s27 = s27 + (s13 * s0); /* 0x324d6: vmla.f32 s27, s13, s0 */
L324da: s5 = (s0 * s0); /* 0x324da: vmul.f32 s5, s0, s0 */
L324de: s20 = s20 + (s25 * s18); /* 0x324de: vmla.f32 s20, s25, s18 */
L324e2: s4 = s4 - (s15 * s0); /* 0x324e2: vmls.f32 s4, s15, s0 */
L324e6: s2 = s2 + (s13 * s0); /* 0x324e6: vmla.f32 s2, s13, s0 */
L324ea: s19 = s19 - (s15 * s0); /* 0x324ea: vmls.f32 s19, s15, s0 */
L324ee: s26 = s26 - (s14 * s25); /* 0x324ee: vmls.f32 s26, s14, s25 */
L324f2: s24 = s24 - (s5 * s6); /* 0x324f2: vmls.f32 s24, s5, s6 */
L324f6: s20 = s20 + (s11 * s0); /* 0x324f6: vmla.f32 s20, s11, s0 */
L324fa: s3 = s3 + (s5 * s8); /* 0x324fa: vmla.f32 s3, s5, s8 */
L324fe: s27 = s27 - (s5 * s9); /* 0x324fe: vmls.f32 s27, s5, s9 */
L32502: s2 = s2 + (s14 * s25); /* 0x32502: vmla.f32 s2, s14, s25 */
L32506: s19 = s19 - (s1 * s25); /* 0x32506: vmls.f32 s19, s1, s25 */
L3250a: s26 = s26 - (s1 * s7); /* 0x3250a: vmls.f32 s26, s1, s7 */
L3250e: s20 = s20 + (s1 * s25); /* 0x3250e: vmla.f32 s20, s1, s25 */
L32512: s0 = 0x1.dd1e820000000p-12f; /* 0x32512: vldr s0, [pc, #248] */
L32516: r0 = (uintptr_t)((uint8_t*)state+528); /* 0x32516: ldr r0, [pc, #0x108] */
L32518: s2 = s2 - (s10 * s25); /* 0x32518: vmls.f32 s2, s10, s25 */
L3251c: s19 = s19 + (s12 * s25); /* 0x3251c: vmla.f32 s19, s12, s25 */
L32520: s26 = s26 + (s5 * s8); /* 0x32520: vmla.f32 s26, s5, s8 */
L32524: s20 = s20 - (s12 * s25); /* 0x32524: vmls.f32 s20, s12, s25 */
L32528: s4 = s4 + (s5 * s30); /* 0x32528: vmla.f32 s4, s5, s30 */
L3252c: s13 = 0x1.dc801e0000000p-6f; /* 0x3252c: vldr s13, [pc, #224] */
L32530: s2 = s2 - (s5 * s9); /* 0x32530: vmls.f32 s2, s5, s9 */
L32534: s19 = s19 + (s5 * s30); /* 0x32534: vmla.f32 s19, s5, s30 */
L32538: r1 = r0 - 0x10; /* 0x32538: sub.w r1, r0, #0x10 */
L3253c: s20 = s20 - (s5 * s6); /* 0x3253c: vmls.f32 s20, s5, s6 */
L32540: s5 = (s26 - s0); /* 0x32540: vsub.f32 s5, s26, s0 */
L32544: s15 = 0x1.42b76e0000000p-4f; /* 0x32544: vldr s15, [pc, #204] */
L32548: s2 = (s2 - s31); /* 0x32548: vsub.f32 s2, s2, s31 */
L3254c: s16 = 0x1.227cd40000000p-4f; /* 0x3254c: vldr s16, [pc, #200] */
L32550: s0 = (s19 + s0); /* 0x32550: vadd.f32 s0, s19, s0 */
L32554: s6 = (s20 + s31); /* 0x32554: vadd.f32 s6, s20, s31 */
L32558: s11 = 0x1.5b7ba60000000p-6f; /* 0x32558: vldr s11, [pc, #192] */
L3255c: s1 = (s24 + s13); /* 0x3255c: vadd.f32 s1, s24, s13 */
L32560: *(float*)(r1 + (0)) = s6; /* 0x32560: vstr s6, [r1] */
L32564: *(float*)(r1 + (4)) = s5; /* 0x32564: vstr s5, [r1, #4] */
L32568: s3 = (s3 - s15); /* 0x32568: vsub.f32 s3, s3, s15 */
L3256c: *(float*)(r1 + (8)) = s2; /* 0x3256c: vstr s2, [r1, #8] */
L32570: s7 = (s27 + s16); /* 0x32570: vadd.f32 s7, s27, s16 */
L32574: *(float*)(r1 + (12)) = s0; /* 0x32574: vstr s0, [r1, #12] */
L32578: s4 = (s4 - s11); /* 0x32578: vsub.f32 s4, s4, s11 */
L3257c: *(float*)(r0 + (0)) = s1; /* 0x3257c: vstr s1, [r0] */
L32580: *(float*)(r0 + (4)) = s3; /* 0x32580: vstr s3, [r0, #4] */
L32584: *(float*)(r0 + (8)) = s7; /* 0x32584: vstr s7, [r0, #8] */
L32588: *(float*)(r0 + (12)) = s4; /* 0x32588: vstr s4, [r0, #12] */
L3258c: ; /* 0x3258c: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
L32590: return; /* 0x32590: bx lr */
}
static void init(uint16_t *knob, uint16_t *tap) {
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
    state[108/4]=state[24/4]*0x1.ffbc7c0000000p-1f;
    state[112/4]=state[24/4]*-0x1.ffbc7c0000000p-1f;
    state[0x17c/4]=gain*0x1.fd5ff80000000p-1f;
    state[0x180/4]=gain*-0x1.e481d40000000p+0f;
    state[0x184/4]=gain*0x1.cba3b20000000p-1f;
    update_tone(); update_presence(knob[1]);
}
static void process(float *data,uint16_t count,volatile uint16_t *knob,uint8_t *bypass,uint8_t *on,uint16_t *tap,uint16_t *ext) {
    (void)bypass;(void)tap;(void)ext;
uintptr_t r0=0,r1=0,r2=0,r3=0,r4=0,r5=0,r6=0,r7=0,r8=0,r9=0,r10=0,r11=0,r12=0,sp=0;
float s0=0,s1=0,s2=0,s3=0,s4=0,s5=0,s6=0,s7=0,s8=0,s9=0,s10=0,s11=0,s12=0,s13=0,s14=0,s15=0,s16=0,s17=0,s18=0,s19=0,s20=0,s21=0,s22=0,s23=0,s24=0,s25=0,s26=0,s27=0,s28=0,s29=0,s30=0,s31=0;
int n=0,z=0,c=0,v=0,fn=0,fz=0,fc=0,fv=0;
    float scratch[22];
    sp = (uintptr_t)scratch;
    r0=(uintptr_t)data; r1=count; r10=count;
    flags_sub(count,0,&n,&z,&c,&v);
L3163a: r12 = ampero_bound_knob8(knob[0]); /* 0x3163a: ldrh.w r12, [r2] */
L3163e: r3 = (uintptr_t)((const uint8_t*)stock_constants+1024); /* 0x3163e: ldr r3, [pc, #0x3f8] */
L31640: r8 = (uintptr_t)((uint8_t*)state+0); /* 0x31640: ldr.w r8, [pc, #0x3f8] */
L31644: r1 = (uintptr_t)((const uint8_t*)stock_constants+0); /* 0x31644: ldr r1, [pc, #0x3f8] */
L31646: r0 = (uintptr_t)((const uint8_t*)stock_constants+2048); /* 0x31646: ldr r0, [pc, #0x3fc] */
L31648: s1 = 5.000000e-01f; /* 0x31648: vmov.f32 s1, #5.000000e-01 */
L3164c: s16 = 0x0.0p+0f; /* 0x3164c: vldr s16, [pc, #1016] */
L31650: r3 = r3 + (r12 << 2); /* 0x31650: add.w r3, r3, r12, lsl #2 */
    r11 = (uintptr_t)on;
L31658: r7 = 0x0; /* 0x31658: mov.w r7, #0x0 */
L3165c: s0 = *(float*)(r3 + (0)); /* 0x3165c: vldr s0, [r3] */
L31660: s1 = (s0 * s1); /* 0x31660: vmul.f32 s1, s0, s1 */
L31664: *(float*)(r8 + (20)) = s1; /* 0x31664: vstr s1, [r8, #20] */
L31668: *(float*)(r8 + (28)) = s0; /* 0x31668: vstr s0, [r8, #28] */
L3166c: r3 = ampero_bound_knob8(knob[1]); /* 0x3166c: ldrh r3, [r2, #0x2] */
L3166e: r3 = r1 + (r3 << 2); /* 0x3166e: add.w r3, r1, r3, lsl #2 */
L31672: s0 = *(float*)(r3 + (0)); /* 0x31672: vldr s0, [r3] */
L31676: *(float*)(r8 + (60)) = s0; /* 0x31676: vstr s0, [r8, #60] */
L3167a: r3 = ampero_bound_knob8(knob[2]); /* 0x3167a: ldrh r3, [r2, #0x4] */
L3167c: s1 = *(float*)(r0 + (0)); /* 0x3167c: vldr s1, [r0] */
L31680: s0 = from_bits(r3); /* 0x31680: vmov s0, r3 */
L31684: s0 = (float)to_bits(s0); /* 0x31684: vcvt.f32.u32 s0, s0 */
L31688: s0 = (s0 * s1); /* 0x31688: vmul.f32 s0, s0, s1 */
L3168c: *(float*)(r8 + (68)) = s0; /* 0x3168c: vstr s0, [r8, #68] */
L31690: r3 = ampero_bound_knob8(knob[3]); /* 0x31690: ldrh r3, [r2, #0x6] */
L31692: r1 = r1 + (r3 << 2); /* 0x31692: add.w r1, r1, r3, lsl #2 */
L31696: s0 = *(float*)(r1 + (0)); /* 0x31696: vldr s0, [r1] */
L3169a: *(float*)(r8 + (36)) = s0; /* 0x3169a: vstr s0, [r8, #36] */
L3169e: r1 = ampero_bound_knob8(knob[4]); /* 0x3169e: ldrh r1, [r2, #0x8] */
L316a0: s0 = from_bits(r1); /* 0x316a0: vmov s0, r1 */
L316a4: s0 = (float)to_bits(s0); /* 0x316a4: vcvt.f32.u32 s0, s0 */
L316a8: s0 = (s0 * s1); /* 0x316a8: vmul.f32 s0, s0, s1 */
L316ac: *(float*)(r8 + (44)) = s0; /* 0x316ac: vstr s0, [r8, #44] */
L316b0: r1 = ampero_bound_knob8(knob[5]); /* 0x316b0: ldrh r1, [r2, #0xa] */
L316b2: s0 = from_bits(r1); /* 0x316b2: vmov s0, r1 */
L316b6: s0 = (float)to_bits(s0); /* 0x316b6: vcvt.f32.u32 s0, s0 */
L316ba: s0 = (s0 * s1); /* 0x316ba: vmul.f32 s0, s0, s1 */
L316be: *(float*)(r8 + (52)) = s0; /* 0x316be: vstr s0, [r8, #52] */
L316c2: ;
L316c6: if (z || n!=v) { ; } /* 0x316c6: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
L316cc: if (z || n!=v) { return; } /* 0x316cc: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
L316d0: s19 = 0x1.a36e2e0000000p-14f; /* 0x316d0: vldr s19, [pc, #888] */
L316d4: s22 = 0x1.ffbc7c0000000p-1f; /* 0x316d4: vldr s22, [pc, #888] */
L316d8: s23 = -0x1.ffbc7c0000000p-1f; /* 0x316d8: vldr s23, [pc, #888] */
L316dc: s24 = -0x1.ff78f80000000p-1f; /* 0x316dc: vldr s24, [pc, #888] */
L316e0: s25 = 0x1.fd5ff80000000p-1f; /* 0x316e0: vldr s25, [pc, #888] */
L316e4: s26 = -0x1.e481d40000000p+0f; /* 0x316e4: vldr s26, [pc, #888] */
L316e8: s27 = 0x1.cba3b20000000p-1f; /* 0x316e8: vldr s27, [pc, #888] */
L316ec: s28 = -0x1.e461100000000p+0f; /* 0x316ec: vldr s28, [pc, #888] */
L316f0: s0 = *(float*)(r8 + (24)); /* 0x316f0: vldr s0, [r8, #24] */
L316f4: s6 = *(float*)(r8 + (20)); /* 0x316f4: vldr s6, [r8, #20] */
L316f8: fn=(s0 < s6); fz=(s0 == s6); fc=(s0 >= s6); fv=0; /* 0x316f8: vcmp.f32 s0, s6 */
L316fc: n=fn; z=fz; c=fc; v=fv; /* 0x316fc: vmrs APSR_nzcv, fpscr */
L31700: if (z) { goto L3172a; } /* 0x31700: beq 0x3172a <_binary_19_Marshell50Jump_bin_start+0x172a> */
L31702: fn=(s6 < s0); fz=(s6 == s0); fc=(s6 >= s0); fv=0; /* 0x31702: vcmpe.f32 s6, s0 */
L31706: n=fn; z=fz; c=fc; v=fv; /* 0x31706: vmrs APSR_nzcv, fpscr */
L3170a: if (z || n!=v) { goto L3171c; } /* 0x3170a: ble 0x3171c <_binary_19_Marshell50Jump_bin_start+0x171c> */
L3170c: s4 = (s0 + s19); /* 0x3170c: vadd.f32 s4, s0, s19 */
L31710: fn=(s4 < s6); fz=(s4 == s6); fc=(s4 >= s6); fv=0; /* 0x31710: vcmpe.f32 s4, s6 */
L31714: n=fn; z=fz; c=fc; v=fv; /* 0x31714: vmrs APSR_nzcv, fpscr */
L31718: if (z || n!=v) { goto L3172e; } /* 0x31718: ble 0x3172e <_binary_19_Marshell50Jump_bin_start+0x172e> */
L3171a: goto L3172a; /* 0x3171a: b 0x3172a <_binary_19_Marshell50Jump_bin_start+0x172a> */
L3171c: s4 = (s0 - s19); /* 0x3171c: vsub.f32 s4, s0, s19 */
L31720: fn=(s4 < s6); fz=(s4 == s6); fc=(s4 >= s6); fv=0; /* 0x31720: vcmpe.f32 s4, s6 */
L31724: n=fn; z=fz; c=fc; v=fv; /* 0x31724: vmrs APSR_nzcv, fpscr */
L31728: if (c) { goto L3172e; } /* 0x31728: bhs 0x3172e <_binary_19_Marshell50Jump_bin_start+0x172e> */
L3172a: s4 = s6; /* 0x3172a: vmov.f32 s4, s6 */
L3172e: *(float*)(r8 + (24)) = s4; /* 0x3172e: vstr s4, [r8, #24] */
L31732: s0 = *(float*)(r8 + (32)); /* 0x31732: vldr s0, [r8, #32] */
L31736: s8 = *(float*)(r8 + (28)); /* 0x31736: vldr s8, [r8, #28] */
L3173a: fn=(s0 < s8); fz=(s0 == s8); fc=(s0 >= s8); fv=0; /* 0x3173a: vcmp.f32 s0, s8 */
L3173e: n=fn; z=fz; c=fc; v=fv; /* 0x3173e: vmrs APSR_nzcv, fpscr */
L31742: if (z) { goto L3176c; } /* 0x31742: beq 0x3176c <_binary_19_Marshell50Jump_bin_start+0x176c> */
L31744: fn=(s8 < s0); fz=(s8 == s0); fc=(s8 >= s0); fv=0; /* 0x31744: vcmpe.f32 s8, s0 */
L31748: n=fn; z=fz; c=fc; v=fv; /* 0x31748: vmrs APSR_nzcv, fpscr */
L3174c: if (z || n!=v) { goto L3175e; } /* 0x3174c: ble 0x3175e <_binary_19_Marshell50Jump_bin_start+0x175e> */
L3174e: s7 = (s0 + s19); /* 0x3174e: vadd.f32 s7, s0, s19 */
L31752: fn=(s7 < s8); fz=(s7 == s8); fc=(s7 >= s8); fv=0; /* 0x31752: vcmpe.f32 s7, s8 */
L31756: n=fn; z=fz; c=fc; v=fv; /* 0x31756: vmrs APSR_nzcv, fpscr */
L3175a: if (z || n!=v) { goto L31770; } /* 0x3175a: ble 0x31770 <_binary_19_Marshell50Jump_bin_start+0x1770> */
L3175c: goto L3176c; /* 0x3175c: b 0x3176c <_binary_19_Marshell50Jump_bin_start+0x176c> */
L3175e: s7 = (s0 - s19); /* 0x3175e: vsub.f32 s7, s0, s19 */
L31762: fn=(s7 < s8); fz=(s7 == s8); fc=(s7 >= s8); fv=0; /* 0x31762: vcmpe.f32 s7, s8 */
L31766: n=fn; z=fz; c=fc; v=fv; /* 0x31766: vmrs APSR_nzcv, fpscr */
L3176a: if (c) { goto L31770; } /* 0x3176a: bhs 0x31770 <_binary_19_Marshell50Jump_bin_start+0x1770> */
L3176c: s7 = s8; /* 0x3176c: vmov.f32 s7, s8 */
L31770: *(float*)(r8 + (32)) = s7; /* 0x31770: vstr s7, [r8, #32] */
L31774: s0 = *(float*)(r8 + (72)); /* 0x31774: vldr s0, [r8, #72] */
L31778: s2 = *(float*)(r8 + (68)); /* 0x31778: vldr s2, [r8, #68] */
L3177c: fn=(s0 < s2); fz=(s0 == s2); fc=(s0 >= s2); fv=0; /* 0x3177c: vcmp.f32 s0, s2 */
L31780: n=fn; z=fz; c=fc; v=fv; /* 0x31780: vmrs APSR_nzcv, fpscr */
L31784: if (z) { goto L317ae; } /* 0x31784: beq 0x317ae <_binary_19_Marshell50Jump_bin_start+0x17ae> */
L31786: fn=(s2 < s0); fz=(s2 == s0); fc=(s2 >= s0); fv=0; /* 0x31786: vcmpe.f32 s2, s0 */
L3178a: n=fn; z=fz; c=fc; v=fv; /* 0x3178a: vmrs APSR_nzcv, fpscr */
L3178e: if (z || n!=v) { goto L317a0; } /* 0x3178e: ble 0x317a0 <_binary_19_Marshell50Jump_bin_start+0x17a0> */
L31790: s0 = (s0 + s19); /* 0x31790: vadd.f32 s0, s0, s19 */
L31794: fn=(s0 < s2); fz=(s0 == s2); fc=(s0 >= s2); fv=0; /* 0x31794: vcmpe.f32 s0, s2 */
L31798: n=fn; z=fz; c=fc; v=fv; /* 0x31798: vmrs APSR_nzcv, fpscr */
L3179c: if (z || n!=v) { goto L317b2; } /* 0x3179c: ble 0x317b2 <_binary_19_Marshell50Jump_bin_start+0x17b2> */
L3179e: goto L317ae; /* 0x3179e: b 0x317ae <_binary_19_Marshell50Jump_bin_start+0x17ae> */
L317a0: s0 = (s0 - s19); /* 0x317a0: vsub.f32 s0, s0, s19 */
L317a4: fn=(s0 < s2); fz=(s0 == s2); fc=(s0 >= s2); fv=0; /* 0x317a4: vcmpe.f32 s0, s2 */
L317a8: n=fn; z=fz; c=fc; v=fv; /* 0x317a8: vmrs APSR_nzcv, fpscr */
L317ac: if (c) { goto L317b2; } /* 0x317ac: bhs 0x317b2 <_binary_19_Marshell50Jump_bin_start+0x17b2> */
L317ae: s0 = s2; /* 0x317ae: vmov.f32 s0, s2 */
L317b2: *(float*)(r8 + (72)) = s0; /* 0x317b2: vstr s0, [r8, #72] */
L317b6: s0 = *(float*)(r8 + (48)); /* 0x317b6: vldr s0, [r8, #48] */
L317ba: s5 = *(float*)(r8 + (44)); /* 0x317ba: vldr s5, [r8, #44] */
L317be: fn=(s0 < s5); fz=(s0 == s5); fc=(s0 >= s5); fv=0; /* 0x317be: vcmp.f32 s0, s5 */
L317c2: n=fn; z=fz; c=fc; v=fv; /* 0x317c2: vmrs APSR_nzcv, fpscr */
L317c6: if (z) { goto L317f0; } /* 0x317c6: beq 0x317f0 <_binary_19_Marshell50Jump_bin_start+0x17f0> */
L317c8: fn=(s5 < s0); fz=(s5 == s0); fc=(s5 >= s0); fv=0; /* 0x317c8: vcmpe.f32 s5, s0 */
L317cc: n=fn; z=fz; c=fc; v=fv; /* 0x317cc: vmrs APSR_nzcv, fpscr */
L317d0: if (z || n!=v) { goto L317e2; } /* 0x317d0: ble 0x317e2 <_binary_19_Marshell50Jump_bin_start+0x17e2> */
L317d2: s0 = (s0 + s19); /* 0x317d2: vadd.f32 s0, s0, s19 */
L317d6: fn=(s0 < s5); fz=(s0 == s5); fc=(s0 >= s5); fv=0; /* 0x317d6: vcmpe.f32 s0, s5 */
L317da: n=fn; z=fz; c=fc; v=fv; /* 0x317da: vmrs APSR_nzcv, fpscr */
L317de: if (z || n!=v) { goto L317f4; } /* 0x317de: ble 0x317f4 <_binary_19_Marshell50Jump_bin_start+0x17f4> */
L317e0: goto L317f0; /* 0x317e0: b 0x317f0 <_binary_19_Marshell50Jump_bin_start+0x17f0> */
L317e2: s0 = (s0 - s19); /* 0x317e2: vsub.f32 s0, s0, s19 */
L317e6: fn=(s0 < s5); fz=(s0 == s5); fc=(s0 >= s5); fv=0; /* 0x317e6: vcmpe.f32 s0, s5 */
L317ea: n=fn; z=fz; c=fc; v=fv; /* 0x317ea: vmrs APSR_nzcv, fpscr */
L317ee: if (c) { goto L317f4; } /* 0x317ee: bhs 0x317f4 <_binary_19_Marshell50Jump_bin_start+0x17f4> */
L317f0: s0 = s5; /* 0x317f0: vmov.f32 s0, s5 */
L317f4: *(float*)(r8 + (48)) = s0; /* 0x317f4: vstr s0, [r8, #48] */
L317f8: s1 = *(float*)(r8 + (56)); /* 0x317f8: vldr s1, [r8, #56] */
L317fc: s3 = *(float*)(r8 + (52)); /* 0x317fc: vldr s3, [r8, #52] */
L31800: fn=(s1 < s3); fz=(s1 == s3); fc=(s1 >= s3); fv=0; /* 0x31800: vcmp.f32 s1, s3 */
L31804: n=fn; z=fz; c=fc; v=fv; /* 0x31804: vmrs APSR_nzcv, fpscr */
L31808: if (z) { goto L31832; } /* 0x31808: beq 0x31832 <_binary_19_Marshell50Jump_bin_start+0x1832> */
L3180a: fn=(s3 < s1); fz=(s3 == s1); fc=(s3 >= s1); fv=0; /* 0x3180a: vcmpe.f32 s3, s1 */
L3180e: n=fn; z=fz; c=fc; v=fv; /* 0x3180e: vmrs APSR_nzcv, fpscr */
L31812: if (z || n!=v) { goto L31824; } /* 0x31812: ble 0x31824 <_binary_19_Marshell50Jump_bin_start+0x1824> */
L31814: s1 = (s1 + s19); /* 0x31814: vadd.f32 s1, s1, s19 */
L31818: fn=(s1 < s3); fz=(s1 == s3); fc=(s1 >= s3); fv=0; /* 0x31818: vcmpe.f32 s1, s3 */
L3181c: n=fn; z=fz; c=fc; v=fv; /* 0x3181c: vmrs APSR_nzcv, fpscr */
L31820: if (z || n!=v) { goto L31836; } /* 0x31820: ble 0x31836 <_binary_19_Marshell50Jump_bin_start+0x1836> */
L31822: goto L31832; /* 0x31822: b 0x31832 <_binary_19_Marshell50Jump_bin_start+0x1832> */
L31824: s1 = (s1 - s19); /* 0x31824: vsub.f32 s1, s1, s19 */
L31828: fn=(s1 < s3); fz=(s1 == s3); fc=(s1 >= s3); fv=0; /* 0x31828: vcmpe.f32 s1, s3 */
L3182c: n=fn; z=fz; c=fc; v=fv; /* 0x3182c: vmrs APSR_nzcv, fpscr */
L31830: if (c) { goto L31836; } /* 0x31830: bhs 0x31836 <_binary_19_Marshell50Jump_bin_start+0x1836> */
L31832: s1 = s3; /* 0x31832: vmov.f32 s1, s3 */
L31836: *(float*)(r8 + (56)) = s1; /* 0x31836: vstr s1, [r8, #56] */
L3183a: r0 = *(uint8_t*)(r11 + (0)); /* 0x3183a: ldrb.w r0, [r11] */
L3183e: flags_sub(r0, 0x0, &n,&z,&c,&v); /* 0x3183e: cmp r0, #0x0 */
L31840: if (z) { goto L323c0; } /* 0x31840: beq.w 0x323c0 <_binary_19_Marshell50Jump_bin_start+0x23c0> */
    r0 = (uintptr_t)data;
L31846: fn=(s4 < s6); fz=(s4 == s6); fc=(s4 >= s6); fv=0; /* 0x31846: vcmp.f32 s4, s6 */
L3184a: r9 = r0 + (r7 << 2); /* 0x3184a: add.w r9, r0, r7, lsl #2 */
L3184e: n=fn; z=fz; c=fc; v=fv; /* 0x3184e: vmrs APSR_nzcv, fpscr */
L31852: s18 = *(float*)(r9 + (0)); /* 0x31852: vldr s18, [r9] */
L31856: *(float*)(r8 + (72)) = s2; /* 0x31856: vstr s2, [r8, #72] */
L3185a: if (z) { goto L31874; } /* 0x3185a: beq 0x31874 <_binary_19_Marshell50Jump_bin_start+0x1874> */
L3185c: r0 = (uintptr_t)((uint8_t*)state+108); /* 0x3185c: ldr r0, [pc, #0x20c] */
L3185e: s2 = (s4 * s22); /* 0x3185e: vmul.f32 s2, s4, s22 */
L31862: s4 = (s4 * s23); /* 0x31862: vmul.f32 s4, s4, s23 */
L31866: *(float*)(r0 + (0)) = s2; /* 0x31866: vstr s2, [r0] */
L3186a: *(float*)(r0 + (4)) = s4; /* 0x3186a: vstr s4, [r0, #4] */
L3186e: flags_sub(r0, 0x6c, &n,&z,&c,&v); r0 = r0 - 0x6c; /* 0x3186e: subs r0, #0x6c */
L31870: *(float*)(r0 + (0)) = s24; /* 0x31870: vstr s24, [r0] */
L31874: fn=(s7 < s8); fz=(s7 == s8); fc=(s7 >= s8); fv=0; /* 0x31874: vcmp.f32 s7, s8 */
L31878: n=fn; z=fz; c=fc; v=fv; /* 0x31878: vmrs APSR_nzcv, fpscr */
L3187c: if (z) { goto L318a6; } /* 0x3187c: beq 0x318a6 <_binary_19_Marshell50Jump_bin_start+0x18a6> */
L3187e: r0 = (uintptr_t)((uint8_t*)state+380); /* 0x3187e: ldr r0, [pc, #0x1f0] */
L31880: r1 = (uintptr_t)((uint8_t*)state+132); /* 0x31880: ldr r1, [pc, #0x1f0] */
L31882: s2 = 0x1.c9454c0000000p-1f; /* 0x31882: vldr s2, [pc, #500] */
L31886: s6 = (s7 * s25); /* 0x31886: vmul.f32 s6, s7, s25 */
L3188a: s4 = (s7 * s26); /* 0x3188a: vmul.f32 s4, s7, s26 */
L3188e: s7 = (s7 * s27); /* 0x3188e: vmul.f32 s7, s7, s27 */
L31892: *(float*)(r0 + (0)) = s6; /* 0x31892: vstr s6, [r0] */
L31896: *(float*)(r0 + (4)) = s4; /* 0x31896: vstr s4, [r0, #4] */
L3189a: *(float*)(r0 + (8)) = s7; /* 0x3189a: vstr s7, [r0, #8] */
L3189e: *(float*)(r1 + (0)) = s28; /* 0x3189e: vstr s28, [r1] */
L318a2: *(float*)(r1 + (4)) = s2; /* 0x318a2: vstr s2, [r1, #4] */
L318a6: fn=(s1 < s3); fz=(s1 == s3); fc=(s1 >= s3); fv=0; /* 0x318a6: vcmp.f32 s1, s3 */
L318aa: n=fn; z=fz; c=fc; v=fv; /* 0x318aa: vmrs APSR_nzcv, fpscr */
L318ae: if (!z) { goto L318cc; } /* 0x318ae: bne 0x318cc <_binary_19_Marshell50Jump_bin_start+0x18cc> */
L318b0: s2 = *(float*)(r8 + (40)); /* 0x318b0: vldr s2, [r8, #40] */
L318b4: s1 = *(float*)(r8 + (36)); /* 0x318b4: vldr s1, [r8, #36] */
L318b8: fn=(s2 < s1); fz=(s2 == s1); fc=(s2 >= s1); fv=0; /* 0x318b8: vcmp.f32 s2, s1 */
L318bc: n=fn; z=fz; c=fc; v=fv; /* 0x318bc: vmrs APSR_nzcv, fpscr */
L318c0: ;
L318c2: if (z) { fn=(s0 < s5); fz=(s0 == s5); fc=(s0 >= s5); fv=0; } /* 0x318c2: vcmpeq.f32 s0, s5 */
L318c6: if (z) { n=fn; z=fz; c=fc; v=fv; } /* 0x318c6: vmrseq APSR_nzcv, fpscr */
L318ca: if (z) { goto L318d8; } /* 0x318ca: beq 0x318d8 <_binary_19_Marshell50Jump_bin_start+0x18d8> */
L318cc: s0 = *(float*)(r8 + (36)); /* 0x318cc: vldr s0, [r8, #36] */
L318d0: *(float*)(r8 + (40)) = s0; /* 0x318d0: vstr s0, [r8, #40] */
L318d4: update_tone(); /* 0x318d4: bl 0x323d8 <_binary_19_Marshell50Jump_bin_start+0x23d8> */
L318d8: s1 = *(float*)(r8 + (64)); /* 0x318d8: vldr s1, [r8, #64] */
L318dc: s0 = *(float*)(r8 + (60)); /* 0x318dc: vldr s0, [r8, #60] */
L318e0: fn=(s1 < s0); fz=(s1 == s0); fc=(s1 >= s0); fv=0; /* 0x318e0: vcmp.f32 s1, s0 */
L318e4: n=fn; z=fz; c=fc; v=fv; /* 0x318e4: vmrs APSR_nzcv, fpscr */
L318e8: if (z) { goto L31984; } /* 0x318e8: beq 0x31984 <_binary_19_Marshell50Jump_bin_start+0x1984> */
L318ea: state[64/4]=state[60/4]; update_presence(knob[1]); goto L31984;
L31984: r0 = (uintptr_t)((uint8_t*)state+200); /* 0x31984: ldr r0, [pc, #0x108] */
L31986: *(float*)(r0 + (0)) = s18; /* 0x31986: vstr s18, [r0] */
L3198a: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x3198a: subs r0, #0xc */
L3198c: s2 = *(float*)(r0 + (0)); /* 0x3198c: vldr s2, [r0] */
L31990: s1 = *(float*)(r0 + (4)); /* 0x31990: vldr s1, [r0, #4] */
L31994: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x31994: adds r0, #0xc */
L31996: s2 = (s18 * s2); /* 0x31996: vmul.f32 s2, s18, s2 */
L3199a: s0 = *(float*)(r0 + (4)); /* 0x3199a: vldr s0, [r0, #4] */
L3199e: s3 = *(float*)(r0 + (8)); /* 0x3199e: vldr s3, [r0, #8] */
L319a2: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x319a2: subs r0, #0xc */
L319a4: s2 = s2 + (s0 * s1); /* 0x319a4: vmla.f32 s2, s0, s1 */
L319a8: s4 = *(float*)(r0 + (8)); /* 0x319a8: vldr s4, [r0, #8] */
L319ac: r0 = (uintptr_t)((uint8_t*)state+76); /* 0x319ac: ldr r0, [pc, #0xe4] */
L319ae: s5 = *(float*)(r0 + (0)); /* 0x319ae: vldr s5, [r0] */
L319b2: r0 = (uintptr_t)((uint8_t*)state+212); /* 0x319b2: ldr r0, [pc, #0xe4] */
L319b4: s2 = s2 + (s3 * s4); /* 0x319b4: vmla.f32 s2, s3, s4 */
L319b8: s1 = *(float*)(r0 + (4)); /* 0x319b8: vldr s1, [r0, #4] */
L319bc: s3 = *(float*)(r0 + (8)); /* 0x319bc: vldr s3, [r0, #8] */
L319c0: r0 = (uintptr_t)((uint8_t*)state+76); /* 0x319c0: ldr r0, [pc, #0xd0] */
L319c2: s2 = s2 - (s1 * s5); /* 0x319c2: vmls.f32 s2, s1, s5 */
L319c6: s4 = *(float*)(r0 + (4)); /* 0x319c6: vldr s4, [r0, #4] */
L319ca: r0 = (uintptr_t)((uint8_t*)state+212); /* 0x319ca: ldr r0, [pc, #0xcc] */
L319cc: s2 = s2 - (s3 * s4); /* 0x319cc: vmls.f32 s2, s3, s4 */
L319d0: *(float*)(r0 + (0)) = s2; /* 0x319d0: vstr s2, [r0] */
L319d4: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x319d4: subs r0, #0xc */
L319d6: *(float*)(r0 + (8)) = s0; /* 0x319d6: vstr s0, [r0, #8] */
L319da: *(float*)(r0 + (4)) = s18; /* 0x319da: vstr s18, [r0, #4] */
L319de: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x319de: adds r0, #0xc */
L319e0: *(float*)(r0 + (8)) = s1; /* 0x319e0: vstr s1, [r0, #8] */
L319e4: *(float*)(r0 + (4)) = s2; /* 0x319e4: vstr s2, [r0, #4] */
L319e8: flags_add(r0, 0x18, &n,&z,&c,&v); r0 = r0 + 0x18; /* 0x319e8: adds r0, #0x18 */
L319ea: *(float*)(r0 + (0)) = s2; /* 0x319ea: vstr s2, [r0] */
L319ee: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x319ee: subs r0, #0xc */
L319f0: s1 = *(float*)(r0 + (0)); /* 0x319f0: vldr s1, [r0] */
L319f4: s0 = *(float*)(r0 + (4)); /* 0x319f4: vldr s0, [r0, #4] */
L319f8: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x319f8: adds r0, #0xc */
L319fa: s1 = (s2 * s1); /* 0x319fa: vmul.f32 s1, s2, s1 */
L319fe: s3 = *(float*)(r0 + (4)); /* 0x319fe: vldr s3, [r0, #4] */
L31a02: s4 = *(float*)(r0 + (8)); /* 0x31a02: vldr s4, [r0, #8] */
L31a06: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31a06: subs r0, #0xc */
L31a08: s1 = s1 + (s3 * s0); /* 0x31a08: vmla.f32 s1, s3, s0 */
L31a0c: s5 = *(float*)(r0 + (8)); /* 0x31a0c: vldr s5, [r0, #8] */
L31a10: r0 = (uintptr_t)((uint8_t*)state+84); /* 0x31a10: ldr r0, [pc, #0x88] */
L31a12: s6 = *(float*)(r0 + (0)); /* 0x31a12: vldr s6, [r0] */
L31a16: r0 = (uintptr_t)((uint8_t*)state+248); /* 0x31a16: ldr r0, [pc, #0x88] */
L31a18: s1 = s1 + (s4 * s5); /* 0x31a18: vmla.f32 s1, s4, s5 */
L31a1c: s4 = 0x1.3333340000000p-3f; /* 0x31a1c: vldr s4, [pc, #132] */
L31a20: s0 = *(float*)(r0 + (4)); /* 0x31a20: vldr s0, [r0, #4] */
L31a24: s5 = *(float*)(r0 + (8)); /* 0x31a24: vldr s5, [r0, #8] */
L31a28: r0 = (uintptr_t)((uint8_t*)state+84); /* 0x31a28: ldr r0, [pc, #0x70] */
L31a2a: s1 = s1 - (s0 * s6); /* 0x31a2a: vmls.f32 s1, s0, s6 */
L31a2e: s7 = *(float*)(r0 + (4)); /* 0x31a2e: vldr s7, [r0, #4] */
L31a32: s1 = s1 - (s5 * s7); /* 0x31a32: vmls.f32 s1, s5, s7 */
L31a36: goto L31aa8; /* 0x31a36: b 0x31aa8 <_binary_19_Marshell50Jump_bin_start+0x1aa8> */
L31aa8: r0 = (uintptr_t)((uint8_t*)state+248); /* 0x31aa8: ldr r0, [pc, #0x3fc] */
L31aaa: s4 = (s1 * s4); /* 0x31aaa: vmul.f32 s4, s1, s4 */
L31aae: *(float*)(r0 + (0)) = s1; /* 0x31aae: vstr s1, [r0] */
L31ab2: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31ab2: subs r0, #0xc */
L31ab4: *(float*)(r0 + (8)) = s3; /* 0x31ab4: vstr s3, [r0, #8] */
L31ab8: *(float*)(r0 + (4)) = s2; /* 0x31ab8: vstr s2, [r0, #4] */
L31abc: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x31abc: adds r0, #0xc */
L31abe: *(float*)(r0 + (8)) = s0; /* 0x31abe: vstr s0, [r0, #8] */
L31ac2: *(float*)(r0 + (4)) = s1; /* 0x31ac2: vstr s1, [r0, #4] */
L31ac6: r0 = (uintptr_t)((uint8_t*)state+116); /* 0x31ac6: ldr r0, [pc, #0x3e4] */
L31ac8: *(float*)(r0 + (0)) = s4; /* 0x31ac8: vstr s4, [r0] */
L31acc: flags_sub(r0, 0x8, &n,&z,&c,&v); r0 = r0 - 0x8; /* 0x31acc: subs r0, #0x8 */
L31ace: s1 = *(float*)(r0 + (0)); /* 0x31ace: vldr s1, [r0] */
L31ad2: flags_add(r0, 0x8, &n,&z,&c,&v); r0 = r0 + 0x8; /* 0x31ad2: adds r0, #0x8 */
L31ad4: s0 = *(float*)(r0 + (4)); /* 0x31ad4: vldr s0, [r0, #4] */
L31ad8: flags_sub(r0, 0x8, &n,&z,&c,&v); r0 = r0 - 0x8; /* 0x31ad8: subs r0, #0x8 */
L31ada: s1 = (s4 * s1); /* 0x31ada: vmul.f32 s1, s4, s1 */
L31ade: s2 = *(float*)(r0 + (4)); /* 0x31ade: vldr s2, [r0, #4] */
L31ae2: flags_add(r0, 0x10, &n,&z,&c,&v); r0 = r0 + 0x10; /* 0x31ae2: adds r0, #0x10 */
L31ae4: s3 = *(float*)(r0 + (4)); /* 0x31ae4: vldr s3, [r0, #4] */
L31ae8: s1 = s1 + (s0 * s2); /* 0x31ae8: vmla.f32 s1, s0, s2 */
L31aec: flags_sub(r0, 0x7c, &n,&z,&c,&v); r0 = r0 - 0x7c; /* 0x31aec: subs r0, #0x7c */
L31aee: s5 = *(float*)(r0 + (0)); /* 0x31aee: vldr s5, [r0] */
L31af2: flags_add(r0, 0x7c, &n,&z,&c,&v); r0 = r0 + 0x7c; /* 0x31af2: adds r0, #0x7c */
L31af4: s1 = s1 - (s3 * s5); /* 0x31af4: vmls.f32 s1, s3, s5 */
L31af8: *(float*)(r0 + (0)) = s1; /* 0x31af8: vstr s1, [r0] */
L31afc: flags_sub(r0, 0x8, &n,&z,&c,&v); r0 = r0 - 0x8; /* 0x31afc: subs r0, #0x8 */
L31afe: *(float*)(r0 + (4)) = s4; /* 0x31afe: vstr s4, [r0, #4] */
L31b02: flags_add(r0, 0x8, &n,&z,&c,&v); r0 = r0 + 0x8; /* 0x31b02: adds r0, #0x8 */
L31b04: *(float*)(r0 + (4)) = s1; /* 0x31b04: vstr s1, [r0, #4] */
L31b08: r0 = (uintptr_t)((uint8_t*)state+356); /* 0x31b08: ldr r0, [pc, #0x3a4] */
L31b0a: *(float*)(r0 + (0)) = s1; /* 0x31b0a: vstr s1, [r0] */
L31b0e: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31b0e: subs r0, #0xc */
L31b10: s6 = *(float*)(r0 + (0)); /* 0x31b10: vldr s6, [r0] */
L31b14: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x31b14: adds r0, #0xc */
L31b16: s3 = *(float*)(r0 + (4)); /* 0x31b16: vldr s3, [r0, #4] */
L31b1a: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31b1a: subs r0, #0xc */
L31b1c: s4 = (s1 * s6); /* 0x31b1c: vmul.f32 s4, s1, s6 */
L31b20: s0 = *(float*)(r0 + (4)); /* 0x31b20: vldr s0, [r0, #4] */
L31b24: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x31b24: adds r0, #0xc */
L31b26: s7 = *(float*)(r0 + (8)); /* 0x31b26: vldr s7, [r0, #8] */
L31b2a: s4 = s4 + (s3 * s0); /* 0x31b2a: vmla.f32 s4, s3, s0 */
L31b2e: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31b2e: subs r0, #0xc */
L31b30: s2 = *(float*)(r0 + (8)); /* 0x31b30: vldr s2, [r0, #8] */
L31b34: flags_add(r0, 0x18, &n,&z,&c,&v); r0 = r0 + 0x18; /* 0x31b34: adds r0, #0x18 */
L31b36: s4 = s4 + (s7 * s2); /* 0x31b36: vmla.f32 s4, s7, s2 */
L31b3a: s5 = *(float*)(r0 + (4)); /* 0x31b3a: vldr s5, [r0, #4] */
L31b3e: s7 = *(float*)(r0 + (8)); /* 0x31b3e: vldr s7, [r0, #8] */
L31b42: s4 = s4 - (s5 * s0); /* 0x31b42: vmls.f32 s4, s5, s0 */
L31b46: s4 = s4 - (s7 * s2); /* 0x31b46: vmls.f32 s4, s7, s2 */
L31b4a: s2 = (s4 / s6); /* 0x31b4a: vdiv.f32 s2, s4, s6 */
L31b4e: *(float*)(r0 + (0)) = s2; /* 0x31b4e: vstr s2, [r0] */
L31b52: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31b52: subs r0, #0xc */
L31b54: *(float*)(r0 + (8)) = s3; /* 0x31b54: vstr s3, [r0, #8] */
L31b58: *(float*)(r0 + (4)) = s1; /* 0x31b58: vstr s1, [r0, #4] */
L31b5c: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x31b5c: adds r0, #0xc */
L31b5e: *(float*)(r0 + (8)) = s5; /* 0x31b5e: vstr s5, [r0, #8] */
L31b62: *(float*)(r0 + (4)) = s2; /* 0x31b62: vstr s2, [r0, #4] */
L31b66: flags_sub(r0, 0x60, &n,&z,&c,&v); r0 = r0 - 0x60; /* 0x31b66: subs r0, #0x60 */
L31b68: *(float*)(r0 + (0)) = s18; /* 0x31b68: vstr s18, [r0] */
L31b6c: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31b6c: subs r0, #0xc */
L31b6e: s0 = *(float*)(r0 + (0)); /* 0x31b6e: vldr s0, [r0] */
L31b72: s1 = *(float*)(r0 + (4)); /* 0x31b72: vldr s1, [r0, #4] */
L31b76: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x31b76: adds r0, #0xc */
L31b78: s0 = (s18 * s0); /* 0x31b78: vmul.f32 s0, s18, s0 */
L31b7c: s3 = *(float*)(r0 + (4)); /* 0x31b7c: vldr s3, [r0, #4] */
L31b80: s5 = *(float*)(r0 + (8)); /* 0x31b80: vldr s5, [r0, #8] */
L31b84: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31b84: subs r0, #0xc */
L31b86: s0 = s0 + (s3 * s1); /* 0x31b86: vmla.f32 s0, s3, s1 */
L31b8a: s6 = *(float*)(r0 + (8)); /* 0x31b8a: vldr s6, [r0, #8] */
L31b8e: r0 = (uintptr_t)((uint8_t*)state+92); /* 0x31b8e: ldr r0, [pc, #0x324] */
L31b90: s4 = *(float*)(r0 + (0)); /* 0x31b90: vldr s4, [r0] */
L31b94: r0 = (uintptr_t)((uint8_t*)state+284); /* 0x31b94: ldr r0, [pc, #0x320] */
L31b96: s0 = s0 + (s5 * s6); /* 0x31b96: vmla.f32 s0, s5, s6 */
L31b9a: s1 = *(float*)(r0 + (4)); /* 0x31b9a: vldr s1, [r0, #4] */
L31b9e: s5 = *(float*)(r0 + (8)); /* 0x31b9e: vldr s5, [r0, #8] */
L31ba2: r0 = (uintptr_t)((uint8_t*)state+92); /* 0x31ba2: ldr r0, [pc, #0x310] */
L31ba4: s0 = s0 - (s1 * s4); /* 0x31ba4: vmls.f32 s0, s1, s4 */
L31ba8: s6 = *(float*)(r0 + (4)); /* 0x31ba8: vldr s6, [r0, #4] */
L31bac: r0 = (uintptr_t)((uint8_t*)state+284); /* 0x31bac: ldr r0, [pc, #0x308] */
L31bae: s0 = s0 - (s5 * s6); /* 0x31bae: vmls.f32 s0, s5, s6 */
L31bb2: *(float*)(r0 + (0)) = s0; /* 0x31bb2: vstr s0, [r0] */
L31bb6: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31bb6: subs r0, #0xc */
L31bb8: *(float*)(r0 + (8)) = s3; /* 0x31bb8: vstr s3, [r0, #8] */
L31bbc: *(float*)(r0 + (4)) = s18; /* 0x31bbc: vstr s18, [r0, #4] */
L31bc0: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x31bc0: adds r0, #0xc */
L31bc2: *(float*)(r0 + (8)) = s1; /* 0x31bc2: vstr s1, [r0, #8] */
L31bc6: *(float*)(r0 + (4)) = s0; /* 0x31bc6: vstr s0, [r0, #4] */
L31bca: flags_add(r0, 0x18, &n,&z,&c,&v); r0 = r0 + 0x18; /* 0x31bca: adds r0, #0x18 */
L31bcc: *(float*)(r0 + (0)) = s0; /* 0x31bcc: vstr s0, [r0] */
L31bd0: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31bd0: subs r0, #0xc */
L31bd2: s4 = *(float*)(r0 + (0)); /* 0x31bd2: vldr s4, [r0] */
L31bd6: s1 = *(float*)(r0 + (4)); /* 0x31bd6: vldr s1, [r0, #4] */
L31bda: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x31bda: adds r0, #0xc */
L31bdc: s4 = (s0 * s4); /* 0x31bdc: vmul.f32 s4, s0, s4 */
L31be0: s3 = *(float*)(r0 + (4)); /* 0x31be0: vldr s3, [r0, #4] */
L31be4: s6 = *(float*)(r0 + (8)); /* 0x31be4: vldr s6, [r0, #8] */
L31be8: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31be8: subs r0, #0xc */
L31bea: s4 = s4 + (s3 * s1); /* 0x31bea: vmla.f32 s4, s3, s1 */
L31bee: s7 = *(float*)(r0 + (8)); /* 0x31bee: vldr s7, [r0, #8] */
L31bf2: r0 = (uintptr_t)((uint8_t*)state+100); /* 0x31bf2: ldr r0, [pc, #0x2c8] */
L31bf4: s5 = *(float*)(r0 + (0)); /* 0x31bf4: vldr s5, [r0] */
L31bf8: r0 = (uintptr_t)((uint8_t*)state+320); /* 0x31bf8: ldr r0, [pc, #0x2c4] */
L31bfa: s4 = s4 + (s6 * s7); /* 0x31bfa: vmla.f32 s4, s6, s7 */
L31bfe: s1 = *(float*)(r0 + (4)); /* 0x31bfe: vldr s1, [r0, #4] */
L31c02: s6 = *(float*)(r0 + (8)); /* 0x31c02: vldr s6, [r0, #8] */
L31c06: r0 = (uintptr_t)((uint8_t*)state+100); /* 0x31c06: ldr r0, [pc, #0x2b4] */
L31c08: s4 = s4 - (s1 * s5); /* 0x31c08: vmls.f32 s4, s1, s5 */
L31c0c: s7 = *(float*)(r0 + (4)); /* 0x31c0c: vldr s7, [r0, #4] */
L31c10: s5 = 0x1.3333340000000p-3f; /* 0x31c10: vldr s5, [pc, #-368] */
L31c14: r0 = (uintptr_t)((uint8_t*)state+320); /* 0x31c14: ldr r0, [pc, #0x2a8] */
L31c16: r1 = (uintptr_t)((uint8_t*)state+132); /* 0x31c16: ldr r1, [pc, #0x2ac] */
L31c18: s4 = s4 - (s6 * s7); /* 0x31c18: vmls.f32 s4, s6, s7 */
L31c1c: *(float*)(r0 + (0)) = s4; /* 0x31c1c: vstr s4, [r0] */
L31c20: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31c20: subs r0, #0xc */
L31c22: s5 = (s4 * s5); /* 0x31c22: vmul.f32 s5, s4, s5 */
L31c26: *(float*)(r0 + (8)) = s3; /* 0x31c26: vstr s3, [r0, #8] */
L31c2a: *(float*)(r0 + (4)) = s0; /* 0x31c2a: vstr s0, [r0, #4] */
L31c2e: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x31c2e: adds r0, #0xc */
L31c30: *(float*)(r0 + (8)) = s1; /* 0x31c30: vstr s1, [r0, #8] */
L31c34: *(float*)(r0 + (4)) = s4; /* 0x31c34: vstr s4, [r0, #4] */
L31c38: flags_add(r0, 0x48, &n,&z,&c,&v); r0 = r0 + 0x48; /* 0x31c38: adds r0, #0x48 */
L31c3a: *(float*)(r0 + (0)) = s5; /* 0x31c3a: vstr s5, [r0] */
L31c3e: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31c3e: subs r0, #0xc */
L31c40: s6 = *(float*)(r1 + (4)); /* 0x31c40: vldr s6, [r1, #4] */
L31c44: s0 = *(float*)(r0 + (0)); /* 0x31c44: vldr s0, [r0] */
L31c48: s3 = *(float*)(r0 + (4)); /* 0x31c48: vldr s3, [r0, #4] */
L31c4c: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x31c4c: adds r0, #0xc */
L31c4e: s0 = (s5 * s0); /* 0x31c4e: vmul.f32 s0, s5, s0 */
L31c52: s1 = *(float*)(r0 + (4)); /* 0x31c52: vldr s1, [r0, #4] */
L31c56: s0 = s0 + (s1 * s3); /* 0x31c56: vmla.f32 s0, s1, s3 */
L31c5a: s3 = *(float*)(r0 + (8)); /* 0x31c5a: vldr s3, [r0, #8] */
L31c5e: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x31c5e: subs r0, #0xc */
L31c60: s4 = *(float*)(r0 + (8)); /* 0x31c60: vldr s4, [r0, #8] */
L31c64: flags_add(r0, 0x18, &n,&z,&c,&v); r0 = r0 + 0x18; /* 0x31c64: adds r0, #0x18 */
L31c66: s0 = s0 + (s3 * s4); /* 0x31c66: vmla.f32 s0, s3, s4 */
L31c6a: s4 = *(float*)(r1 + (0)); /* 0x31c6a: vldr s4, [r1] */
L31c6e: s3 = *(float*)(r0 + (4)); /* 0x31c6e: vldr s3, [r0, #4] */
L31c72: r1 = r0 - 0xc; /* 0x31c72: sub.w r1, r0, #0xc */
L31c76: s0 = s0 - (s3 * s4); /* 0x31c76: vmls.f32 s0, s3, s4 */
L31c7a: s4 = *(float*)(r0 + (8)); /* 0x31c7a: vldr s4, [r0, #8] */
L31c7e: s0 = s0 - (s4 * s6); /* 0x31c7e: vmls.f32 s0, s4, s6 */
L31c82: *(float*)(r0 + (0)) = s0; /* 0x31c82: vstr s0, [r0] */
L31c86: *(float*)(r1 + (8)) = s1; /* 0x31c86: vstr s1, [r1, #8] */
L31c8a: *(float*)(r1 + (4)) = s5; /* 0x31c8a: vstr s5, [r1, #4] */
L31c8e: *(float*)(r0 + (8)) = s3; /* 0x31c8e: vstr s3, [r0, #8] */
L31c92: *(float*)(r0 + (4)) = s0; /* 0x31c92: vstr s0, [r0, #4] */
L31c96: r1 = r0 + 0x24; /* 0x31c96: add.w r1, r0, #0x24 */
L31c9a: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x31c9a: adds r0, #0xc */
L31c9c: *(float*)(r1 + (0)) = s0; /* 0x31c9c: vstr s0, [r1] */
L31ca0: s1 = *(float*)(r0 + (0)); /* 0x31ca0: vldr s1, [r0] */
L31ca4: s3 = *(float*)(r0 + (4)); /* 0x31ca4: vldr s3, [r0, #4] */
L31ca8: s4 = *(float*)(r1 + (4)); /* 0x31ca8: vldr s4, [r1, #4] */
L31cac: s1 = (s0 * s1); /* 0x31cac: vmul.f32 s1, s0, s1 */
L31cb0: s5 = *(float*)(r0 + (8)); /* 0x31cb0: vldr s5, [r0, #8] */
L31cb4: flags_add(r0, 0x24, &n,&z,&c,&v); r0 = r0 + 0x24; /* 0x31cb4: adds r0, #0x24 */
L31cb6: r2 = r0 - 0x18; /* 0x31cb6: sub.w r2, r0, #0x18 */
L31cba: s1 = s1 + (s4 * s3); /* 0x31cba: vmla.f32 s1, s4, s3 */
L31cbe: s3 = *(float*)(r1 + (8)); /* 0x31cbe: vldr s3, [r1, #8] */
L31cc2: s6 = *(float*)(r2 + (8)); /* 0x31cc2: vldr s6, [r2, #8] */
L31cc6: s1 = s1 + (s3 * s5); /* 0x31cc6: vmla.f32 s1, s3, s5 */
L31cca: s3 = *(float*)(r2 + (4)); /* 0x31cca: vldr s3, [r2, #4] */
L31cce: s5 = *(float*)(r0 + (4)); /* 0x31cce: vldr s5, [r0, #4] */
L31cd2: s1 = s1 - (s5 * s3); /* 0x31cd2: vmls.f32 s1, s5, s3 */
L31cd6: s3 = *(float*)(r0 + (8)); /* 0x31cd6: vldr s3, [r0, #8] */
L31cda: s1 = s1 - (s3 * s6); /* 0x31cda: vmls.f32 s1, s3, s6 */
L31cde: s6 = *(float*)(r2 + (0)); /* 0x31cde: vldr s6, [r2] */
L31ce2: s3 = (s1 / s6); /* 0x31ce2: vdiv.f32 s3, s1, s6 */
L31ce6: *(float*)(r0 + (0)) = s3; /* 0x31ce6: vstr s3, [r0] */
L31cea: *(float*)(r1 + (8)) = s4; /* 0x31cea: vstr s4, [r1, #8] */
L31cee: *(float*)(r1 + (4)) = s0; /* 0x31cee: vstr s0, [r1, #4] */
L31cf2: *(float*)(r0 + (8)) = s5; /* 0x31cf2: vstr s5, [r0, #8] */
L31cf6: *(float*)(r0 + (4)) = s3; /* 0x31cf6: vstr s3, [r0, #4] */
L31cfa: r1 = r0 + 0x24; /* 0x31cfa: add.w r1, r0, #0x24 */
L31cfe: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x31cfe: adds r0, #0xc */
L31d00: *(float*)(r1 + (0)) = s3; /* 0x31d00: vstr s3, [r1] */
L31d04: s0 = *(float*)(r0 + (0)); /* 0x31d04: vldr s0, [r0] */
L31d08: s1 = *(float*)(r0 + (4)); /* 0x31d08: vldr s1, [r0, #4] */
L31d0c: s5 = *(float*)(r1 + (4)); /* 0x31d0c: vldr s5, [r1, #4] */
L31d10: s0 = (s3 * s0); /* 0x31d10: vmul.f32 s0, s3, s0 */
L31d14: s4 = *(float*)(r0 + (8)); /* 0x31d14: vldr s4, [r0, #8] */
L31d18: flags_add(r0, 0x24, &n,&z,&c,&v); r0 = r0 + 0x24; /* 0x31d18: adds r0, #0x24 */
L31d1a: r2 = r0 - 0x18; /* 0x31d1a: sub.w r2, r0, #0x18 */
L31d1e: s0 = s0 + (s5 * s1); /* 0x31d1e: vmla.f32 s0, s5, s1 */
L31d22: s1 = *(float*)(r1 + (8)); /* 0x31d22: vldr s1, [r1, #8] */
L31d26: s6 = *(float*)(r2 + (8)); /* 0x31d26: vldr s6, [r2, #8] */
L31d2a: s0 = s0 + (s1 * s4); /* 0x31d2a: vmla.f32 s0, s1, s4 */
L31d2e: s1 = *(float*)(r2 + (4)); /* 0x31d2e: vldr s1, [r2, #4] */
L31d32: s4 = *(float*)(r0 + (4)); /* 0x31d32: vldr s4, [r0, #4] */
L31d36: s0 = s0 - (s4 * s1); /* 0x31d36: vmls.f32 s0, s4, s1 */
L31d3a: s1 = *(float*)(r0 + (8)); /* 0x31d3a: vldr s1, [r0, #8] */
L31d3e: s0 = s0 - (s1 * s6); /* 0x31d3e: vmls.f32 s0, s1, s6 */
L31d42: s30 = 0x1.3333340000000p-2f; /* 0x31d42: vldr s30, [pc, #388] */
L31d46: s6 = *(float*)(r2 + (0)); /* 0x31d46: vldr s6, [r2] */
L31d4a: s21 = 3.000000e+00f; /* 0x31d4a: vmov.f32 s21, #3.000000e+00 */
L31d4e: s20 = 2.000000e+00f; /* 0x31d4e: vmov.f32 s20, #2.000000e+00 */
L31d52: r5 = sp + 0x48; /* 0x31d52: add r5, sp, #0x48 */
L31d54: s1 = (s0 / s6); /* 0x31d54: vdiv.f32 s1, s0, s6 */
L31d58: r4 = sp + 0x30; /* 0x31d58: add r4, sp, #0x30 */
L31d5a: *(float*)(r0 + (0)) = s1; /* 0x31d5a: vstr s1, [r0] */
L31d5e: *(float*)(r1 + (8)) = s5; /* 0x31d5e: vstr s5, [r1, #8] */
L31d62: *(float*)(r1 + (4)) = s3; /* 0x31d62: vstr s3, [r1, #4] */
L31d66: s0 = (s2 + s1); /* 0x31d66: vadd.f32 s0, s2, s1 */
L31d6a: *(float*)(r0 + (8)) = s4; /* 0x31d6a: vstr s4, [r0, #8] */
L31d6e: *(float*)(r0 + (4)) = s1; /* 0x31d6e: vstr s1, [r0, #4] */
L31d72: *(float*)(r8 + (4)) = s0; /* 0x31d72: vstr s0, [r8, #4] */
L31d76: s1 = *(float*)(r8 + (8)); /* 0x31d76: vldr s1, [r8, #8] */
L31d7a: *(float*)(sp + (72)) = s1; /* 0x31d7a: vstr s1, [sp, #72] */
L31d7e: s2 = (s0 - s1); /* 0x31d7e: vsub.f32 s2, s0, s1 */
L31d82: s0 = (s2 / s21); /* 0x31d82: vdiv.f32 s0, s2, s21 */
L31d86: s2 = (s1 + s0); /* 0x31d86: vadd.f32 s2, s1, s0 */
L31d8a: *(float*)(sp + (76)) = s2; /* 0x31d8a: vstr s2, [sp, #76] */
L31d8e: s2 = s1; /* 0x31d8e: vmov.f32 s2, s1 */
L31d92: s1 = s1 + (s0 * s21); /* 0x31d92: vmla.f32 s1, s0, s21 */
L31d96: s2 = s2 + (s0 * s20); /* 0x31d96: vmla.f32 s2, s0, s20 */
L31d9a: *(float*)(sp + (80)) = s2; /* 0x31d9a: vstr s2, [sp, #80] */
L31d9e: *(float*)(sp + (84)) = s1; /* 0x31d9e: vstr s1, [sp, #84] */
L31da2: s18 = 0x1.9000000000000p+5f; /* 0x31da2: vldr s18, [pc, #296] */
L31da6: s29 = -0x1.9000000000000p+5f; /* 0x31da6: vldr s29, [pc, #296] */
L31daa: r6 = 0x4; z=(r6==0); n=((int32_t)r6<0); /* 0x31daa: movs r6, #0x4 */
L31dac: s17 = 1.000000e+00f; /* 0x31dac: vmov.f32 s17, #1.000000e+00 */
L31db0: s0 = *(float*)(r5 + (0)); /* 0x31db0: vldr s0, [r5] */
L31db4: fn=(s0 < 0.0f); fz=(s0 == 0.0f); fc=(s0 >= 0.0f); fv=0; /* 0x31db4: vcmpe.f32 s0, #0 */
L31db8: n=fn; z=fz; c=fc; v=fv; /* 0x31db8: vmrs APSR_nzcv, fpscr */
L31dbc: ;
L31dbe: if (!c) { s1 = -s0; } /* 0x31dbe: vneglo.f32 s1, s0 */
L31dc2: if (c) { s1 = s0; } /* 0x31dc2: vmovhs.f32 s1, s0 */
L31dc6: fn=(s0 < s18); fz=(s0 == s18); fc=(s0 >= s18); fv=0; /* 0x31dc6: vcmpe.f32 s0, s18 */
L31dca: n=fn; z=fz; c=fc; v=fv; /* 0x31dca: vmrs APSR_nzcv, fpscr */
L31dce: ;
L31dd0: if (n==v) { s0 = s18; } /* 0x31dd0: vmovge.f32 s0, s18 */
L31dd4: if (n==v) { goto L31e12; } /* 0x31dd4: bge 0x31e12 <_binary_19_Marshell50Jump_bin_start+0x1e12> */
L31dd6: fn=(s0 < s29); fz=(s0 == s29); fc=(s0 >= s29); fv=0; /* 0x31dd6: vcmpe.f32 s0, s29 */
L31dda: n=fn; z=fz; c=fc; v=fv; /* 0x31dda: vmrs APSR_nzcv, fpscr */
L31dde: ;
L31de0: if (!c || z) { s0 = s29; } /* 0x31de0: vmovls.f32 s0, s29 */
L31de4: if (!c || z) { goto L31e12; } /* 0x31de4: bls 0x31e12 <_binary_19_Marshell50Jump_bin_start+0x1e12> */
L31de6: fn=(s0 < 0.0f); fz=(s0 == 0.0f); fc=(s0 >= 0.0f); fv=0; /* 0x31de6: vcmpe.f32 s0, #0 */
L31dea: n=fn; z=fz; c=fc; v=fv; /* 0x31dea: vmrs APSR_nzcv, fpscr */
L31dee: s0 = s30; /* 0x31dee: vmov.f32 s0, s30 */
L31df2: s0 = -(s0 * s1); /* 0x31df2: vnmul.f32 s0, s0, s1 */
L31df6: if (z || n!=v) { goto L31e06; } /* 0x31df6: ble 0x31e06 <_binary_19_Marshell50Jump_bin_start+0x1e06> */
L31df8: s0=stock_exp(s0); /* 0x31df8: bl 0x30418 <_binary_19_Marshell50Jump_bin_start+0x418> */
L31dfc: s0 = (s17 - s0); /* 0x31dfc: vsub.f32 s0, s17, s0 */
L31e00: s0 = (s0 * s18); /* 0x31e00: vmul.f32 s0, s0, s18 */
L31e04: goto L31e12; /* 0x31e04: b 0x31e12 <_binary_19_Marshell50Jump_bin_start+0x1e12> */
L31e06: s0=stock_exp(s0); /* 0x31e06: bl 0x30418 <_binary_19_Marshell50Jump_bin_start+0x418> */
L31e0a: s0 = (s17 - s0); /* 0x31e0a: vsub.f32 s0, s17, s0 */
L31e0e: s0 = (s0 * s29); /* 0x31e0e: vmul.f32 s0, s0, s29 */
L31e12: flags_add(r5, 0x4, &n,&z,&c,&v); r5 = r5 + 0x4; /* 0x31e12: adds r5, r5, #0x4 */
L31e14: flags_sub(r6, 0x1, &n,&z,&c,&v); r6 = r6 - 0x1; /* 0x31e14: subs r6, r6, #0x1 */
L31e16: *(float*)r4 = s0; r4 += 4; /* 0x31e16: vstmia r4!, {s0} */
L31e1a: if (!z) { goto L31db0; } /* 0x31e1a: bne 0x31db0 <_binary_19_Marshell50Jump_bin_start+0x1db0> */
    s18 = fir_push(&fir_input, (const float *)(sp + 48));
L31e7c: r0 = (uintptr_t)((uint8_t*)state+544); /* 0x31e7c: ldr r0, [pc, #0x60] */
L31e7e: s0 = 0x1.47ae140000000p-6f; /* 0x31e7e: vldr s0, [pc, #92] */
L31e82: r2 = r0 - 0x20; /* 0x31e82: sub.w r2, r0, #0x20 */
L31e86: r1 = r0 + 0x10; /* 0x31e86: add.w r1, r0, #0x10 */
L31e8a: s1 = (s18 * s0); /* 0x31e8a: vmul.f32 s1, s18, s0 */
L31e8e: s0 = *(float*)(r8 + (4)); /* 0x31e8e: vldr s0, [r8, #4] */
L31e92: r3 = r0 - 0x10; /* 0x31e92: sub.w r3, r0, #0x10 */
L31e96: *(float*)(r8 + (8)) = s0; /* 0x31e96: vstr s0, [r8, #8] */
L31e9a: *(float*)(r0 + (0)) = s1; /* 0x31e9a: vstr s1, [r0] */
L31e9e: s0 = *(float*)(r2 + (0)); /* 0x31e9e: vldr s0, [r2] */
L31ea2: s7 = *(float*)(r2 + (4)); /* 0x31ea2: vldr s7, [r2, #4] */
L31ea6: goto L31ee4; /* 0x31ea6: b 0x31ee4 <_binary_19_Marshell50Jump_bin_start+0x1ee4> */
L31ee4: s0 = (s1 * s0); /* 0x31ee4: vmul.f32 s0, s1, s0 */
L31ee8: s2 = *(float*)(r0 + (4)); /* 0x31ee8: vldr s2, [r0, #4] */
L31eec: s8 = *(float*)(r2 + (8)); /* 0x31eec: vldr s8, [r2, #8] */
L31ef0: s3 = *(float*)(r0 + (8)); /* 0x31ef0: vldr s3, [r0, #8] */
L31ef4: s0 = s0 + (s2 * s7); /* 0x31ef4: vmla.f32 s0, s2, s7 */
L31ef8: s10 = *(float*)(r2 + (12)); /* 0x31ef8: vldr s10, [r2, #12] */
L31efc: s9 = *(float*)(r0 + (12)); /* 0x31efc: vldr s9, [r0, #12] */
L31f00: s11 = *(float*)(r3 + (4)); /* 0x31f00: vldr s11, [r3, #4] */
L31f04: s4 = *(float*)(r1 + (4)); /* 0x31f04: vldr s4, [r1, #4] */
L31f08: s12 = *(float*)(r3 + (8)); /* 0x31f08: vldr s12, [r3, #8] */
L31f0c: s0 = s0 + (s3 * s8); /* 0x31f0c: vmla.f32 s0, s3, s8 */
L31f10: s5 = *(float*)(r1 + (8)); /* 0x31f10: vldr s5, [r1, #8] */
L31f14: s13 = *(float*)(r1 + (12)); /* 0x31f14: vldr s13, [r1, #12] */
L31f18: s14 = *(float*)(r3 + (12)); /* 0x31f18: vldr s14, [r3, #12] */
L31f1c: s6 = *(float*)(r3 + (0)); /* 0x31f1c: vldr s6, [r3] */
L31f20: r3 = sp + 0x20; /* 0x31f20: add r3, sp, #0x20 */
L31f22: s0 = s0 + (s9 * s10); /* 0x31f22: vmla.f32 s0, s9, s10 */
L31f26: r2 = sp + 0x8; /* 0x31f26: add r2, sp, #0x8 */
L31f28: s0 = s0 - (s4 * s11); /* 0x31f28: vmls.f32 s0, s4, s11 */
L31f2c: s0 = s0 - (s5 * s12); /* 0x31f2c: vmls.f32 s0, s5, s12 */
L31f30: s0 = s0 - (s13 * s14); /* 0x31f30: vmls.f32 s0, s13, s14 */
L31f34: s18 = (s0 / s6); /* 0x31f34: vdiv.f32 s18, s0, s6 */
L31f38: *(float*)(r1 + (0)) = s18; /* 0x31f38: vstr s18, [r1] */
L31f3c: *(float*)(r0 + (12)) = s3; /* 0x31f3c: vstr s3, [r0, #12] */
L31f40: *(float*)(r0 + (8)) = s2; /* 0x31f40: vstr s2, [r0, #8] */
L31f44: *(float*)(r0 + (4)) = s1; /* 0x31f44: vstr s1, [r0, #4] */
L31f48: *(float*)(r1 + (12)) = s5; /* 0x31f48: vstr s5, [r1, #12] */
L31f4c: *(float*)(r1 + (8)) = s4; /* 0x31f4c: vstr s4, [r1, #8] */
L31f50: *(float*)(r1 + (4)) = s18; /* 0x31f50: vstr s18, [r1, #4] */
L31f54: *(float*)(r8 + (12)) = s18; /* 0x31f54: vstr s18, [r8, #12] */
L31f58: s1 = *(float*)(r8 + (16)); /* 0x31f58: vldr s1, [r8, #16] */
L31f5c: s3 = -2.000000e+00f; /* 0x31f5c: vmov.f32 s3, #-2.000000e+00 */
L31f60: s4 = -2.500000e+01f; /* 0x31f60: vmov.f32 s4, #-2.500000e+01 */
L31f64: s5 = 0x1.0000000000000p-10f; /* 0x31f64: vldr s5, [pc, #1016] */
L31f68: s2 = (s18 - s1); /* 0x31f68: vsub.f32 s2, s18, s1 */
L31f6c: s6 = s1; /* 0x31f6c: vmov.f32 s6, s1 */
L31f70: *(float*)(sp + (32)) = s1; /* 0x31f70: vstr s1, [sp, #32] */
L31f74: r0 = 0x0; z=(r0==0); n=((int32_t)r0<0); /* 0x31f74: movs r0, #0x0 */
L31f76: s0 = (s2 / s21); /* 0x31f76: vdiv.f32 s0, s2, s21 */
L31f7a: s2 = s1; /* 0x31f7a: vmov.f32 s2, s1 */
L31f7e: s2 = s2 + (s0 * s20); /* 0x31f7e: vmla.f32 s2, s0, s20 */
L31f82: s6 = s6 + (s0 * s21); /* 0x31f82: vmla.f32 s6, s0, s21 */
L31f86: s0 = (s1 + s0); /* 0x31f86: vadd.f32 s0, s1, s0 */
L31f8a: *(float*)(sp + (36)) = s0; /* 0x31f8a: vstr s0, [sp, #36] */
L31f8e: *(float*)(sp + (40)) = s2; /* 0x31f8e: vstr s2, [sp, #40] */
L31f92: *(float*)(sp + (44)) = s6; /* 0x31f92: vstr s6, [sp, #44] */
L31f96: ; /* 0x31f96: nop  */
L31f98: r1 = r3 + (r0 << 2); /* 0x31f98: add.w r1, r3, r0, lsl #2 */
L31f9c: s0 = *(float*)(r1 + (0)); /* 0x31f9c: vldr s0, [r1] */
L31fa0: r1 = to_bits(s0); /* 0x31fa0: vmov r1, s0 */
L31fa4: fn=(s16 < s0); fz=(s16 == s0); fc=(s16 >= s0); fv=0; /* 0x31fa4: vcmpe.f32 s16, s0 */
L31fa8: n=fn; z=fz; c=fc; v=fv; /* 0x31fa8: vmrs APSR_nzcv, fpscr */
L31fac: s1 = -s0; /* 0x31fac: vneg.f32 s1, s0 */
L31fb0: s1 = (!fz && fn==fv) ? s1 : s0; /* 0x31fb0: vselgt.f32 s1, s1, s0 */
L31fb4: flags_sub(r1, 0x40000000, &n,&z,&c,&v); /* 0x31fb4: cmp.w r1, #0x40000000 */
L31fb8: ;
L31fba: if (n==v) { r1 = r2 + (r0 << 2); } /* 0x31fba: addge.w r1, r2, r0, lsl #2 */
L31fbe: if (n==v) { *(float*)(r1 + (0)) = s20; } /* 0x31fbe: vstrge s20, [r1] */
L31fc2: if (n==v) { goto L32064; } /* 0x31fc2: bge 0x32064 <_binary_19_Marshell50Jump_bin_start+0x2064> */
L31fc4: r1 = to_bits(s0); /* 0x31fc4: vmov r1, s0 */
L31fc8: flags_sub(r1, 0xc0000000, &n,&z,&c,&v); /* 0x31fc8: cmp.w r1, #0xc0000000 */
L31fcc: ;
L31fce: if (c) { r1 = r2 + (r0 << 2); } /* 0x31fce: addhs.w r1, r2, r0, lsl #2 */
L31fd2: if (c) { *(float*)(r1 + (0)) = s3; } /* 0x31fd2: vstrhs s3, [r1] */
L31fd6: if (c) { goto L32064; } /* 0x31fd6: bhs 0x32064 <_binary_19_Marshell50Jump_bin_start+0x2064> */
L31fd8: fn=(s0 < 0.0f); fz=(s0 == 0.0f); fc=(s0 >= 0.0f); fv=0; /* 0x31fd8: vcmpe.f32 s0, #0 */
L31fdc: r1 = r2 + (r0 << 2); /* 0x31fdc: add.w r1, r2, r0, lsl #2 */
L31fe0: n=fn; z=fz; c=fc; v=fv; /* 0x31fe0: vmrs APSR_nzcv, fpscr */
L31fe4: if (z || n!=v) { goto L32024; } /* 0x31fe4: ble 0x32024 <_binary_19_Marshell50Jump_bin_start+0x2024> */
L31fe6: s1 = (s1 * s4); /* 0x31fe6: vmul.f32 s1, s1, s4 */
L31fea: s0 = s17; /* 0x31fea: vmov.f32 s0, s17 */
L31fee: s0 = s0 + (s1 * s5); /* 0x31fee: vmla.f32 s0, s1, s5 */
L31ff2: s1 = (s0 * s0); /* 0x31ff2: vmul.f32 s1, s0, s0 */
L31ff6: s1 = (s1 * s1); /* 0x31ff6: vmul.f32 s1, s1, s1 */
L31ffa: s1 = (s1 * s1); /* 0x31ffa: vmul.f32 s1, s1, s1 */
L31ffe: s1 = (s1 * s1); /* 0x31ffe: vmul.f32 s1, s1, s1 */
L32002: s1 = (s1 * s1); /* 0x32002: vmul.f32 s1, s1, s1 */
L32006: s1 = (s1 * s1); /* 0x32006: vmul.f32 s1, s1, s1 */
L3200a: s0 = (s1 * s1); /* 0x3200a: vmul.f32 s0, s1, s1 */
L3200e: s1 = (s0 * s0); /* 0x3200e: vmul.f32 s1, s0, s0 */
L32012: s1 = (s1 * s1); /* 0x32012: vmul.f32 s1, s1, s1 */
L32016: s1 = (s1 * s1); /* 0x32016: vmul.f32 s1, s1, s1 */
L3201a: s0 = (s17 - s1); /* 0x3201a: vsub.f32 s0, s17, s1 */
L3201e: s0 = (s0 * s20); /* 0x3201e: vmul.f32 s0, s0, s20 */
L32022: goto L32060; /* 0x32022: b 0x32060 <_binary_19_Marshell50Jump_bin_start+0x2060> */
L32024: s0 = (s1 * s4); /* 0x32024: vmul.f32 s0, s1, s4 */
L32028: s2 = s17; /* 0x32028: vmov.f32 s2, s17 */
L3202c: s2 = s2 + (s0 * s5); /* 0x3202c: vmla.f32 s2, s0, s5 */
L32030: s0 = (s2 * s2); /* 0x32030: vmul.f32 s0, s2, s2 */
L32034: s0 = (s0 * s0); /* 0x32034: vmul.f32 s0, s0, s0 */
L32038: s0 = (s0 * s0); /* 0x32038: vmul.f32 s0, s0, s0 */
L3203c: s0 = (s0 * s0); /* 0x3203c: vmul.f32 s0, s0, s0 */
L32040: s0 = (s0 * s0); /* 0x32040: vmul.f32 s0, s0, s0 */
L32044: s0 = (s0 * s0); /* 0x32044: vmul.f32 s0, s0, s0 */
L32048: s0 = (s0 * s0); /* 0x32048: vmul.f32 s0, s0, s0 */
L3204c: s0 = (s0 * s0); /* 0x3204c: vmul.f32 s0, s0, s0 */
L32050: s0 = (s0 * s0); /* 0x32050: vmul.f32 s0, s0, s0 */
L32054: s0 = (s0 * s0); /* 0x32054: vmul.f32 s0, s0, s0 */
L32058: s0 = (s17 - s0); /* 0x32058: vsub.f32 s0, s17, s0 */
L3205c: s0 = (s0 * s3); /* 0x3205c: vmul.f32 s0, s0, s3 */
L32060: *(float*)(r1 + (0)) = s0; /* 0x32060: vstr s0, [r1] */
L32064: flags_add(r0, 0x1, &n,&z,&c,&v); r0 = r0 + 0x1; /* 0x32064: adds r0, r0, #0x1 */
L32066: flags_sub(r0, 0x4, &n,&z,&c,&v); /* 0x32066: cmp r0, #0x4 */
L32068: if (n!=v) { goto L31f98; } /* 0x32068: blt 0x31f98 <_binary_19_Marshell50Jump_bin_start+0x1f98> */
    s29 = fir_push(&fir_output, (const float *)(sp + 8));
L320c8: r0 = (uintptr_t)((uint8_t*)state+600); /* 0x320c8: ldr r0, [pc, #0x29c] */
L320ca: *(float*)(r8 + (16)) = s18; /* 0x320ca: vstr s18, [r8, #16] */
L320ce: r2 = r0 - 0x18; /* 0x320ce: sub.w r2, r0, #0x18 */
L320d2: *(float*)(r0 + (0)) = s29; /* 0x320d2: vstr s29, [r0] */
L320d6: s1 = *(float*)(r2 + (0)); /* 0x320d6: vldr s1, [r2] */
L320da: s0 = *(float*)(r2 + (4)); /* 0x320da: vldr s0, [r2, #4] */
L320de: s3 = *(float*)(r0 + (4)); /* 0x320de: vldr s3, [r0, #4] */
L320e2: s1 = (s29 * s1); /* 0x320e2: vmul.f32 s1, s29, s1 */
L320e6: s2 = *(float*)(r2 + (8)); /* 0x320e6: vldr s2, [r2, #8] */
L320ea: s5 = *(float*)(r0 + (8)); /* 0x320ea: vldr s5, [r0, #8] */
L320ee: r1 = r0 + 0xc; /* 0x320ee: add.w r1, r0, #0xc */
L320f2: s1 = s1 + (s3 * s0); /* 0x320f2: vmla.f32 s1, s3, s0 */
L320f6: r2 = r0 - 0xc; /* 0x320f6: sub.w r2, r0, #0xc */
L320fa: s0 = *(float*)(r1 + (4)); /* 0x320fa: vldr s0, [r1, #4] */
L320fe: s4 = *(float*)(r2 + (4)); /* 0x320fe: vldr s4, [r2, #4] */
L32102: s1 = s1 + (s5 * s2); /* 0x32102: vmla.f32 s1, s5, s2 */
L32106: s2 = *(float*)(r1 + (8)); /* 0x32106: vldr s2, [r1, #8] */
L3210a: s5 = *(float*)(r2 + (8)); /* 0x3210a: vldr s5, [r2, #8] */
L3210e: s1 = s1 - (s0 * s4); /* 0x3210e: vmls.f32 s1, s0, s4 */
L32112: s4 = *(float*)(r2 + (0)); /* 0x32112: vldr s4, [r2] */
L32116: s1 = s1 - (s2 * s5); /* 0x32116: vmls.f32 s1, s2, s5 */
L3211a: s2 = (s1 / s4); /* 0x3211a: vdiv.f32 s2, s1, s4 */
L3211e: *(float*)(r1 + (0)) = s2; /* 0x3211e: vstr s2, [r1] */
L32122: *(float*)(r0 + (8)) = s3; /* 0x32122: vstr s3, [r0, #8] */
L32126: *(float*)(r0 + (4)) = s29; /* 0x32126: vstr s29, [r0, #4] */
L3212a: flags_add(r0, 0x18, &n,&z,&c,&v); r0 = r0 + 0x18; /* 0x3212a: adds r0, #0x18 */
L3212c: *(float*)(r1 + (8)) = s0; /* 0x3212c: vstr s0, [r1, #8] */
L32130: *(float*)(r1 + (4)) = s2; /* 0x32130: vstr s2, [r1, #4] */
L32134: *(float*)(r0 + (0)) = s2; /* 0x32134: vstr s2, [r0] */
L32138: flags_add(r0, 0x18, &n,&z,&c,&v); r0 = r0 + 0x18; /* 0x32138: adds r0, #0x18 */
L3213a: s1 = *(float*)(r0 + (0)); /* 0x3213a: vldr s1, [r0] */
L3213e: s3 = *(float*)(r0 + (4)); /* 0x3213e: vldr s3, [r0, #4] */
L32142: flags_sub(r0, 0x18, &n,&z,&c,&v); r0 = r0 - 0x18; /* 0x32142: subs r0, #0x18 */
L32144: s1 = (s2 * s1); /* 0x32144: vmul.f32 s1, s2, s1 */
L32148: s0 = *(float*)(r0 + (4)); /* 0x32148: vldr s0, [r0, #4] */
L3214c: s4 = *(float*)(r0 + (8)); /* 0x3214c: vldr s4, [r0, #8] */
L32150: flags_add(r0, 0x18, &n,&z,&c,&v); r0 = r0 + 0x18; /* 0x32150: adds r0, #0x18 */
L32152: s1 = s1 + (s0 * s3); /* 0x32152: vmla.f32 s1, s0, s3 */
L32156: s5 = *(float*)(r0 + (8)); /* 0x32156: vldr s5, [r0, #8] */
L3215a: r0 = (uintptr_t)((uint8_t*)state+140); /* 0x3215a: ldr r0, [pc, #0x210] */
L3215c: s6 = *(float*)(r0 + (0)); /* 0x3215c: vldr s6, [r0] */
L32160: s1 = s1 + (s4 * s5); /* 0x32160: vmla.f32 s1, s4, s5 */
L32164: r0 = r1 + 0x18; /* 0x32164: add.w r0, r1, #0x18 */
L32168: s3 = *(float*)(r0 + (4)); /* 0x32168: vldr s3, [r0, #4] */
L3216c: s4 = *(float*)(r0 + (8)); /* 0x3216c: vldr s4, [r0, #8] */
L32170: r0 = (uintptr_t)((uint8_t*)state+140); /* 0x32170: ldr r0, [pc, #0x1f8] */
L32172: s1 = s1 - (s3 * s6); /* 0x32172: vmls.f32 s1, s3, s6 */
L32176: s5 = *(float*)(r0 + (4)); /* 0x32176: vldr s5, [r0, #4] */
L3217a: r0 = r1 + 0x18; /* 0x3217a: add.w r0, r1, #0x18 */
L3217e: s1 = s1 - (s4 * s5); /* 0x3217e: vmls.f32 s1, s4, s5 */
L32182: *(float*)(r0 + (0)) = s1; /* 0x32182: vstr s1, [r0] */
L32186: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x32186: subs r0, #0xc */
L32188: *(float*)(r0 + (8)) = s0; /* 0x32188: vstr s0, [r0, #8] */
L3218c: *(float*)(r0 + (4)) = s2; /* 0x3218c: vstr s2, [r0, #4] */
L32190: flags_add(r0, 0xc, &n,&z,&c,&v); r0 = r0 + 0xc; /* 0x32190: adds r0, #0xc */
L32192: *(float*)(r0 + (8)) = s3; /* 0x32192: vstr s3, [r0, #8] */
L32196: *(float*)(r0 + (4)) = s1; /* 0x32196: vstr s1, [r0, #4] */
L3219a: flags_add(r0, 0x18, &n,&z,&c,&v); r0 = r0 + 0x18; /* 0x3219a: adds r0, #0x18 */
L3219c: *(float*)(r0 + (0)) = s1; /* 0x3219c: vstr s1, [r0] */
L321a0: flags_add(r0, 0x18, &n,&z,&c,&v); r0 = r0 + 0x18; /* 0x321a0: adds r0, #0x18 */
L321a2: s2 = *(float*)(r0 + (0)); /* 0x321a2: vldr s2, [r0] */
L321a6: s3 = *(float*)(r0 + (4)); /* 0x321a6: vldr s3, [r0, #4] */
L321aa: flags_sub(r0, 0x18, &n,&z,&c,&v); r0 = r0 - 0x18; /* 0x321aa: subs r0, #0x18 */
L321ac: s2 = (s1 * s2); /* 0x321ac: vmul.f32 s2, s1, s2 */
L321b0: s0 = *(float*)(r0 + (4)); /* 0x321b0: vldr s0, [r0, #4] */
L321b4: s4 = *(float*)(r0 + (8)); /* 0x321b4: vldr s4, [r0, #8] */
L321b8: flags_add(r0, 0x18, &n,&z,&c,&v); r0 = r0 + 0x18; /* 0x321b8: adds r0, #0x18 */
L321ba: s2 = s2 + (s0 * s3); /* 0x321ba: vmla.f32 s2, s0, s3 */
L321be: s5 = *(float*)(r0 + (8)); /* 0x321be: vldr s5, [r0, #8] */
L321c2: r0 = (uintptr_t)((uint8_t*)state+148); /* 0x321c2: ldr r0, [pc, #0x1ac] */
L321c4: s6 = *(float*)(r0 + (0)); /* 0x321c4: vldr s6, [r0] */
L321c8: s2 = s2 + (s4 * s5); /* 0x321c8: vmla.f32 s2, s4, s5 */
L321cc: r0 = r1 + 0x3c; /* 0x321cc: add.w r0, r1, #0x3c */
L321d0: s3 = *(float*)(r0 + (4)); /* 0x321d0: vldr s3, [r0, #4] */
L321d4: s4 = *(float*)(r0 + (8)); /* 0x321d4: vldr s4, [r0, #8] */
L321d8: r0 = (uintptr_t)((uint8_t*)state+148); /* 0x321d8: ldr r0, [pc, #0x194] */
L321da: s2 = s2 - (s3 * s6); /* 0x321da: vmls.f32 s2, s3, s6 */
L321de: s5 = *(float*)(r0 + (4)); /* 0x321de: vldr s5, [r0, #4] */
L321e2: r0 = r1 + 0x6c; /* 0x321e2: add.w r0, r1, #0x6c */
L321e6: r1 = r0 - 0x30; /* 0x321e6: sub.w r1, r0, #0x30 */
L321ea: s2 = s2 - (s4 * s5); /* 0x321ea: vmls.f32 s2, s4, s5 */
L321ee: *(float*)(r1 + (0)) = s2; /* 0x321ee: vstr s2, [r1] */
L321f2: r1 = r0 - 0x3c; /* 0x321f2: sub.w r1, r0, #0x3c */
L321f6: *(float*)(r1 + (8)) = s0; /* 0x321f6: vstr s0, [r1, #8] */
L321fa: *(float*)(r1 + (4)) = s1; /* 0x321fa: vstr s1, [r1, #4] */
L321fe: r1 = r0 - 0x30; /* 0x321fe: sub.w r1, r0, #0x30 */
L32202: *(float*)(r1 + (8)) = s3; /* 0x32202: vstr s3, [r1, #8] */
L32206: *(float*)(r1 + (4)) = s2; /* 0x32206: vstr s2, [r1, #4] */
L3220a: r1 = r0 - 0x18; /* 0x3220a: sub.w r1, r0, #0x18 */
L3220e: *(float*)(r1 + (0)) = s2; /* 0x3220e: vstr s2, [r1] */
L32212: s0 = *(float*)(r0 + (0)); /* 0x32212: vldr s0, [r0] */
L32216: s3 = *(float*)(r0 + (4)); /* 0x32216: vldr s3, [r0, #4] */
L3221a: s1 = *(float*)(r1 + (4)); /* 0x3221a: vldr s1, [r1, #4] */
L3221e: s0 = (s2 * s0); /* 0x3221e: vmul.f32 s0, s2, s0 */
L32222: s5 = *(float*)(r0 + (8)); /* 0x32222: vldr s5, [r0, #8] */
L32226: r1 = r0 - 0xc; /* 0x32226: sub.w r1, r0, #0xc */
L3222a: flags_sub(r0, 0x18, &n,&z,&c,&v); r0 = r0 - 0x18; /* 0x3222a: subs r0, #0x18 */
L3222c: s0 = s0 + (s1 * s3); /* 0x3222c: vmla.f32 s0, s1, s3 */
L32230: s4 = *(float*)(r0 + (8)); /* 0x32230: vldr s4, [r0, #8] */
L32234: r0 = (uintptr_t)((uint8_t*)state+156); /* 0x32234: ldr r0, [pc, #0x13c] */
L32236: s3 = *(float*)(r1 + (4)); /* 0x32236: vldr s3, [r1, #4] */
L3223a: s6 = *(float*)(r0 + (0)); /* 0x3223a: vldr s6, [r0] */
L3223e: s0 = s0 + (s4 * s5); /* 0x3223e: vmla.f32 s0, s4, s5 */
L32242: s4 = *(float*)(r1 + (8)); /* 0x32242: vldr s4, [r1, #8] */
L32246: s5 = *(float*)(r0 + (4)); /* 0x32246: vldr s5, [r0, #4] */
L3224a: r0 = r1 + 0x18; /* 0x3224a: add.w r0, r1, #0x18 */
L3224e: r3 = r0 - 0x24; /* 0x3224e: sub.w r3, r0, #0x24 */
L32252: r2 = r0 + 0x18; /* 0x32252: add.w r2, r0, #0x18 */
L32256: s0 = s0 - (s3 * s6); /* 0x32256: vmls.f32 s0, s3, s6 */
L3225a: s0 = s0 - (s4 * s5); /* 0x3225a: vmls.f32 s0, s4, s5 */
L3225e: *(float*)(r1 + (0)) = s0; /* 0x3225e: vstr s0, [r1] */
L32262: *(float*)(r3 + (8)) = s1; /* 0x32262: vstr s1, [r3, #8] */
L32266: *(float*)(r3 + (4)) = s2; /* 0x32266: vstr s2, [r3, #4] */
L3226a: *(float*)(r1 + (8)) = s3; /* 0x3226a: vstr s3, [r1, #8] */
L3226e: *(float*)(r1 + (4)) = s0; /* 0x3226e: vstr s0, [r1, #4] */
L32272: *(float*)(r0 + (0)) = s0; /* 0x32272: vstr s0, [r0] */
L32276: s1 = *(float*)(r2 + (0)); /* 0x32276: vldr s1, [r2] */
L3227a: s2 = *(float*)(r2 + (4)); /* 0x3227a: vldr s2, [r2, #4] */
L3227e: s3 = *(float*)(r0 + (4)); /* 0x3227e: vldr s3, [r0, #4] */
L32282: s1 = (s0 * s1); /* 0x32282: vmul.f32 s1, s0, s1 */
L32286: s5 = *(float*)(r2 + (8)); /* 0x32286: vldr s5, [r2, #8] */
L3228a: s4 = *(float*)(r0 + (8)); /* 0x3228a: vldr s4, [r0, #8] */
L3228e: r2 = (uintptr_t)((uint8_t*)state+164); /* 0x3228e: ldr r2, [pc, #0xe8] */
L32290: r1 = r0 + 0xc; /* 0x32290: add.w r1, r0, #0xc */
L32294: s1 = s1 + (s3 * s2); /* 0x32294: vmla.f32 s1, s3, s2 */
L32298: s2 = *(float*)(r1 + (4)); /* 0x32298: vldr s2, [r1, #4] */
L3229c: s6 = *(float*)(r2 + (0)); /* 0x3229c: vldr s6, [r2] */
L322a0: r3 = r0 + 0x3c; /* 0x322a0: add.w r3, r0, #0x3c */
L322a4: s1 = s1 + (s4 * s5); /* 0x322a4: vmla.f32 s1, s4, s5 */
L322a8: s4 = *(float*)(r1 + (8)); /* 0x322a8: vldr s4, [r1, #8] */
L322ac: s5 = *(float*)(r2 + (4)); /* 0x322ac: vldr s5, [r2, #4] */
L322b0: r2 = r0 + 0x24; /* 0x322b0: add.w r2, r0, #0x24 */
L322b4: s1 = s1 - (s2 * s6); /* 0x322b4: vmls.f32 s1, s2, s6 */
L322b8: s1 = s1 - (s4 * s5); /* 0x322b8: vmls.f32 s1, s4, s5 */
L322bc: *(float*)(r1 + (0)) = s1; /* 0x322bc: vstr s1, [r1] */
L322c0: *(float*)(r0 + (8)) = s3; /* 0x322c0: vstr s3, [r0, #8] */
L322c4: *(float*)(r0 + (4)) = s0; /* 0x322c4: vstr s0, [r0, #4] */
L322c8: *(float*)(r1 + (8)) = s2; /* 0x322c8: vstr s2, [r1, #8] */
L322cc: *(float*)(r1 + (4)) = s1; /* 0x322cc: vstr s1, [r1, #4] */
L322d0: *(float*)(r2 + (0)) = s1; /* 0x322d0: vstr s1, [r2] */
L322d4: s0 = *(float*)(r3 + (0)); /* 0x322d4: vldr s0, [r3] */
L322d8: s4 = *(float*)(r3 + (4)); /* 0x322d8: vldr s4, [r3, #4] */
L322dc: s2 = *(float*)(r2 + (4)); /* 0x322dc: vldr s2, [r2, #4] */
L322e0: s0 = (s1 * s0); /* 0x322e0: vmul.f32 s0, s1, s0 */
L322e4: s5 = *(float*)(r3 + (8)); /* 0x322e4: vldr s5, [r3, #8] */
L322e8: s3 = *(float*)(r2 + (8)); /* 0x322e8: vldr s3, [r2, #8] */
L322ec: r3 = r0 + 0x30; /* 0x322ec: add.w r3, r0, #0x30 */
L322f0: r0 = (uintptr_t)((uint8_t*)state+172); /* 0x322f0: ldr r0, [pc, #0x88] */
L322f2: s0 = s0 + (s2 * s4); /* 0x322f2: vmla.f32 s0, s2, s4 */
L322f6: s0 = s0 + (s3 * s5); /* 0x322f6: vmla.f32 s0, s3, s5 */
L322fa: s4 = *(float*)(r0 + (0)); /* 0x322fa: vldr s4, [r0] */
L322fe: s3 = *(float*)(r3 + (4)); /* 0x322fe: vldr s3, [r3, #4] */
L32302: s5 = *(float*)(r0 + (4)); /* 0x32302: vldr s5, [r0, #4] */
L32306: flags_add(r1, 0x3c, &n,&z,&c,&v); r1 = r1 + 0x3c; /* 0x32306: adds r1, #0x3c */
L32308: r0 = r1 + 0x18; /* 0x32308: add.w r0, r1, #0x18 */
L3230c: s0 = s0 - (s3 * s4); /* 0x3230c: vmls.f32 s0, s3, s4 */
L32310: s4 = *(float*)(r3 + (8)); /* 0x32310: vldr s4, [r3, #8] */
L32314: s0 = s0 - (s4 * s5); /* 0x32314: vmls.f32 s0, s4, s5 */
L32318: *(float*)(r3 + (0)) = s0; /* 0x32318: vstr s0, [r3] */
L3231c: *(float*)(r2 + (8)) = s2; /* 0x3231c: vstr s2, [r2, #8] */
L32320: *(float*)(r2 + (4)) = s1; /* 0x32320: vstr s1, [r2, #4] */
L32324: *(float*)(r3 + (8)) = s3; /* 0x32324: vstr s3, [r3, #8] */
L32328: *(float*)(r3 + (4)) = s0; /* 0x32328: vstr s0, [r3, #4] */
L3232c: *(float*)(r1 + (0)) = s0; /* 0x3232c: vstr s0, [r1] */
L32330: s1 = *(float*)(r0 + (0)); /* 0x32330: vldr s1, [r0] */
L32334: s3 = *(float*)(r0 + (4)); /* 0x32334: vldr s3, [r0, #4] */
L32338: s4 = *(float*)(r0 + (8)); /* 0x32338: vldr s4, [r0, #8] */
L3233c: s2 = (s0 * s1); /* 0x3233c: vmul.f32 s2, s0, s1 */
L32340: s1 = *(float*)(r1 + (4)); /* 0x32340: vldr s1, [r1, #4] */
L32344: r2 = (uintptr_t)((uint8_t*)state+180); /* 0x32344: ldr r2, [pc, #0x38] */
L32346: flags_sub(r0, 0xc, &n,&z,&c,&v); r0 = r0 - 0xc; /* 0x32346: subs r0, #0xc */
L32348: s2 = s2 + (s1 * s3); /* 0x32348: vmla.f32 s2, s1, s3 */
L3234c: s3 = *(float*)(r1 + (8)); /* 0x3234c: vldr s3, [r1, #8] */
L32350: s2 = s2 + (s3 * s4); /* 0x32350: vmla.f32 s2, s3, s4 */
L32354: s4 = *(float*)(r2 + (0)); /* 0x32354: vldr s4, [r2] */
L32358: s3 = *(float*)(r0 + (4)); /* 0x32358: vldr s3, [r0, #4] */
L3235c: goto L32384; /* 0x3235c: b 0x32384 <_binary_19_Marshell50Jump_bin_start+0x2384> */
L32384: s2 = s2 - (s3 * s4); /* 0x32384: vmls.f32 s2, s3, s4 */
L32388: s5 = *(float*)(r2 + (4)); /* 0x32388: vldr s5, [r2, #4] */
L3238c: s4 = *(float*)(r0 + (8)); /* 0x3238c: vldr s4, [r0, #8] */
L32390: s2 = s2 - (s4 * s5); /* 0x32390: vmls.f32 s2, s4, s5 */
L32394: *(float*)(r0 + (0)) = s2; /* 0x32394: vstr s2, [r0] */
L32398: *(float*)(r1 + (8)) = s1; /* 0x32398: vstr s1, [r1, #8] */
L3239c: *(float*)(r1 + (4)) = s0; /* 0x3239c: vstr s0, [r1, #4] */
L323a0: s0 = 0x1.99999a0000000p-1f; /* 0x323a0: vldr s0, [pc, #48] */
L323a4: *(float*)(r0 + (8)) = s3; /* 0x323a4: vstr s3, [r0, #8] */
L323a8: *(float*)(r0 + (4)) = s2; /* 0x323a8: vstr s2, [r0, #4] */
L323ac: s0 = (s2 * s0); /* 0x323ac: vmul.f32 s0, s2, s0 */
L323b0: s1 = *(float*)(r8 + (72)); /* 0x323b0: vldr s1, [r8, #72] */
L323b4: s0 = (s0 * s1); /* 0x323b4: vmul.f32 s0, s0, s1 */
L323b8: *(float*)(r9 + (0)) = s0; /* 0x323b8: vstr s0, [r9] */
L323bc: *(float*)(r9 + (4)) = s0; /* 0x323bc: vstr s0, [r9, #4] */
L323c0: flags_add(r7, 0x2, &n,&z,&c,&v); r7 = r7 + 0x2; /* 0x323c0: adds r7, r7, #0x2 */
L323c2: flags_sub(r7, r10, &n,&z,&c,&v); /* 0x323c2: cmp r7, r10 */
L323c4: if (n!=v) { goto L316f0; } /* 0x323c4: blt.w 0x316f0 <_binary_19_Marshell50Jump_bin_start+0x16f0> */
L323ca: ; /* 0x323ca: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
L323d0: return; /* 0x323d0: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}
AMPERO_EFFECT(init,process);
