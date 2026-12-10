"""Translate stock reverb routines and coefficient data to Cortex-M7 C."""

import argparse
import hashlib
import json
import re
import struct
import subprocess
import tempfile
from pathlib import Path

import build_effects as build

BASE = 0x49000
RAM = 0x20021800
SDRAM = 0x80720000
MODELS = {
    0: ('Room', 'room_reverb', 0x4C018,
        '7ec97e34ba2c6f84842fcbd63892781894dc3b48c8a976b092ef2322dd78f052',
        ('Mix', 'Pre Delay', 'Decay', 'Trail'), (50, 40, 60, 0)),
    1: ('Hall', 'hall_reverb', 0x4C044,
        '4e07edd94179c705584c16c6d0ea474c05d9243527681a9ecc8f4e170cbb4fba',
        ('Mix', 'Pre Delay', 'Decay', 'Trail'), (40, 40, 70, 0)),
    2: ('Church', 'church_reverb', 0x4C044,
        '855a86d48095374894723182a89fceddd4e9f255eb95558687d82e211e1ca144',
        ('Mix', 'Pre Delay', 'Decay', 'Trail'), (40, 40, 70, 0)),
    3: ('Plate', 'plate_reverb', 0x4C068,
        '26064745194e2ac8c8489ce102a5e8a368054f1fb017ce6d6977abab7ac462c1',
        ('Mix', 'Decay', 'High Damp', 'Trail'), (40, 50, 50, 0)),
    4: ('Spring', 'spring_reverb', 0x4C040,
        '78abaefb6e35419542feaeb3ffd80e1fbc3780b5eb9ab7d386c56d98d9b69e4d',
        ('Mix', 'Decay', 'Tone', 'Trail'), (50, 50, 50, 0)),
    5: ('Izumi', 'izumi_reverb', 0x4BFF4,
        'a0bacdfeb0eeb0047360f4a82d764c65a8feea8d43474ee7fcc4d9abf03a1bb8',
        ('Mix', 'Decay', 'Trail'), (50, 70, 0)),
    6: ('Northstar', 'northstar_reverb', 0x4C000,
        'bc08cbce61d2d850abdc91dd74e8ef77485f34cad543bc8bb722820037f8e5ee',
        ('Mix', 'Decay', 'Trail'), (50, 70, 0)),
    7: ('Oceandeep', 'oceandeep_reverb', 0x4C000,
        '92533498e2fbbea30df043b78ad660e70d8ab5c78ed0b8cd47fbd528a211af99',
        ('Mix', 'Decay', 'Trail'), (50, 70, 0)),
    8: ('SweetSpace', 'sweetspace_reverb', 0x4BFB0,
        '069840af98e1fdd875e4e44c11a19f33286ed4598a907d99ca9508a41cd18000',
        ('Mix', 'Pre Delay', 'Decay', 'Lo End', 'Hi End', 'Trail'), (50, 30, 50, 80, 60, 0)),
    9: ('Shimmer', 'shimmer_reverb', 0x4CEEC,
        '5bb8e36560083ddd9a59c2ed5cac959c5964055af36ad75ae3b79e778f9e81b9',
        ('Mix', 'Pre Delay', 'Decay', 'Lo End', 'Hi End', 'Trail'), (50, 40, 50, 30, 40, 0)),
    10: ('Church', 'cloud_reverb', 0x4AD68,
         'b4c6dd9ace2e47d6eaa590dcf240906c6d2812d384305c86d5b409c1e961bd08',
         ('Mix', 'Pre Delay', 'Decay', 'Low Damp', 'Hi Damp', 'Mod', 'Trail'), (25, 30, 90, 0, 0, 100, 0)),
}
CONDITIONS = {
    'eq': 'z', 'ne': '!z', 'hs': 'c', 'cs': 'c', 'lo': '!c', 'cc': '!c',
    'mi': 'n', 'pl': '!n', 'vs': 'v', 'vc': '!v', 'hi': 'c && !z',
    'ls': '!c || z', 'ge': 'n == v', 'lt': 'n != v',
    'gt': '!z && n == v', 'le': 'z || n != v',
}
OPCODES = set('''
    add adds addw and ands asr asrs b bfc bfi bic bics bl bx cbz cmn cmp it ite itt itte
    ittee ittt itttt ldm ldr ldrb ldrd ldrh lsl lsls lsr lsrs mov movs movw mul
    mvn nop orr orrs pop push rsb stm str strb strd strh sub subs tst ubfx umull uxtb vabs
    vadd vcmp vcmpe vcvt vdiv vldr vldmia vmla vmls vmov vmrs vmul vneg vnmls vnmul vpop
    vpush vstmia vstr vsub
'''.split())
MEMORY = {
    'ldr': 'Word', 'ldrb': 'uint8_t', 'ldrh': 'volatile uint16_t',
    'str': 'Word', 'strb': 'uint8_t', 'strh': 'uint16_t', 'vldr': 'Sample', 'vstr': 'Sample',
}
BYTECODE_ROW = re.compile(r'\s*([0-9a-f]+):\s+((?:[0-9a-f]{4} ?)+)\s+\t(\S+)\s*(.*)')


def op_and_condition(op):
    mnemonic = op.split('.')[0]
    if mnemonic not in OPCODES and mnemonic[-2:] in CONDITIONS:
        return mnemonic[:-2], mnemonic[-2:]
    return mnemonic, None


def split_args(operand):
    return re.split(r',\s*(?![^\[]*\])(?![^\{]*\})', operand)


def disassemble(blob):
    with tempfile.TemporaryDirectory() as work:
        name = Path(work) / 'stock.bin'
        elf = name.with_suffix('.elf')
        name.write_bytes(blob)
        subprocess.run([build.tool('llvm-objcopy'), '-I', 'binary', '-O', 'elf32-littlearm',
                        '--rename-section', '.data=.text,alloc,load,code,readonly', name, elf],
                       check=True)
        asm = subprocess.check_output([build.tool('llvm-objdump'), '-d',
                                      '--triple=thumbv7em-none-eabi',
                                      '--mattr=+vfp4d16sp,+dsp',
                                      f'--adjust-vma={BASE:#x}', elf], text=True)
    return {
        int(address, 16): (op, re.split(r'[@<]', arg, maxsplit=1)[0].strip(), len(raw.split()) * 2)
        for line in asm.splitlines()
        if (match := BYTECODE_ROW.fullmatch(line))
        for address, raw, op, arg in (match.groups(),)
    }


def reachable_functions(rows, init, process, replacements):
    functions = {}
    entries = {init, process}
    while entries:
        entry = min(entries)
        entries.remove(entry)
        function = {}
        pending = [entry]
        while pending:
            address = pending.pop()
            if address in function:
                continue
            if address in replacements:
                resume, instruction = replacements[address]
                function[address] = ('cold_wave', (resume, instruction))
                pending.append(resume)
                continue
            op, arg, size = rows[address]
            function[address] = (op, arg)
            mnemonic, condition = op_and_condition(op)
            if mnemonic in ('b', 'cbz'):
                pending.append(int(arg.split(',')[-1].strip(), 16))
            elif mnemonic == 'bl':
                target = int(arg, 16)
                if target not in functions and target != entry:
                    entries.add(target)
            returns = (mnemonic in ('b', 'bx') or mnemonic == 'pop' and 'pc' in arg or
                       mnemonic == 'ldr' and arg.startswith('pc,'))
            if condition or not returns:
                pending.append(address + size)
        functions[entry] = function
    return functions


def register(name):
    return {'sp': 'r13', 'lr': 'r14', 'pc': 'r15'}.get(name, name)


def value(operand, address):
    if operand == 'pc':
        return f'{address + 4:#x}u'
    if ', ' in operand:
        source, shift = operand.split(', ', 1)
        direction, amount = shift.split()
        return f'{direction}({register(source)}, {register(amount.lstrip("#"))})'
    return register(operand.lstrip('#'))


def register_list(operand):
    return [register(name.strip()) for name in operand.strip('{}').split(',')]


def emit(address, op, arg, blob, table):
    if op == 'cold_wave':
        resume, instruction = arg
        return instruction + f' goto L{resume:x};'
    mnemonic, condition = op_and_condition(op)
    operands = split_args(arg)
    dest = register(operands[0])
    val = lambda operand: value(operand, address)

    if mnemonic.startswith('it') or mnemonic == 'nop':
        code = ';'
    elif mnemonic in ('b', 'bl', 'bx', 'cbz'):
        if mnemonic == 'bx':
            assert arg == 'lr'
            code = 'return;'
        elif mnemonic == 'cbz':
            code = f'if (!{dest}) goto L{int(operands[1], 16):x};'
        elif mnemonic == 'b':
            code = f'goto L{int(arg, 16):x};'
        else:
            code = f'f{int(arg, 16):x}(regs);'
    elif mnemonic in ('push', 'pop', 'vpush', 'vpop', 'ldm', 'stm', 'vldmia', 'vstmia'):
        stack = mnemonic.endswith(('push', 'pop'))
        load = mnemonic in ('pop', 'vpop', 'ldm', 'vldmia')
        fp = mnemonic.startswith('v')
        base = 'r13' if stack else register(dest.rstrip('!'))
        names = register_list(operands[-1])
        if mnemonic in ('vpush', 'vpop'):
            names = [f's{i}' for dreg in names for i in (int(dreg[1:]) * 2, int(dreg[1:]) * 2 + 1)]
        code = ''
        if stack and not load:
            code += f'r13 -= {len(names) * 4}; '
        for i, name in enumerate(names):
            access = f'*({"Sample" if fp else "Word"}*)({base} + {i * 4})'
            if load:
                if name != 'r15':
                    code += f'{name} = {access}; '
            else:
                code += f'{access} = {name}; '
        if stack and load or not stack and dest.endswith('!'):
            code += f'{base} += {len(names) * 4}; '
        if stack and 'r15' in names:
            code += 'return;'
    elif mnemonic in MEMORY or mnemonic in ('ldrd', 'strd'):
        index = 2 if mnemonic in ('ldrd', 'strd') else 1
        memory = operands[index]
        base, _, offset = memory.rstrip('!').strip('[]').partition(', ')
        if base == 'pc':
            target = ((address + 4) & ~3) + int(offset.lstrip('#') or '0', 0)
            number, = struct.unpack_from('<I', blob, target - BASE)
            if mnemonic == 'vldr':
                expression = f'from_bits({number:#010x}u)'
            elif RAM <= number < RAM + 0x2800:
                expression = f'(uintptr_t)(state + {number - RAM:#x})'
            elif SDRAM <= number < SDRAM + 0x60000:
                expression = f'((uintptr_t)AMPERO_SDRAM + {number - SDRAM:#x})'
            elif table <= number < BASE + len(blob):
                expression = f'((uintptr_t)coefficients + {number - table:#x})'
            else:
                expression = f'{number:#010x}u'
            code = f'{dest} = {expression};'
        else:
            base = register(base)
            shift = val(offset) if offset else '0'
            location = base if memory.endswith('!') else f'{base} + ({shift})'
            code = f'{base} += ({shift}); ' if memory.endswith('!') else ''
            if dest == 'r15':
                code += f'{base} += {val(operands[-1])}; return;'
            elif mnemonic in ('ldrd', 'strd'):
                second = register(operands[1])
                pair = (f'{dest} = *(Word*)at; {second} = *(Word*)(at + 4);' if mnemonic == 'ldrd'
                        else f'*(Word*)at = {dest}; *(Word*)(at + 4) = {second};')
                code += f'{{ const uintptr_t at = {location}; {pair} }}'
            else:
                access = f'*({MEMORY[mnemonic]}*)({location})'
                code += f'{access} = {dest};' if mnemonic in ('str', 'strb', 'strh', 'vstr') else f'{dest} = {access};'
            if dest != 'r15' and len(operands) > index + 1:
                code += f' {base} += {val(operands[-1])};'
    elif mnemonic == 'vmov':
        source = operands[1]
        if source.startswith('#'):
            rhs = source[1:] + 'f'
        elif dest.startswith('s') and not source.startswith('s'):
            rhs = f'from_bits({val(source)})'
        elif dest.startswith('r') and source.startswith('s'):
            rhs = f'to_bits({source})'
        else:
            rhs = source
        code = f'{dest} = {rhs};'
    elif mnemonic in ('vadd', 'vsub', 'vmul', 'vnmul', 'vdiv', 'vmla', 'vmls', 'vnmls'):
        _, left, right = operands
        operator = {'vadd': '+', 'vsub': '-', 'vmul': '*', 'vnmul': '*', 'vdiv': '/',
                    'vmla': '*', 'vmls': '*', 'vnmls': '*'}[mnemonic]
        expression = f'({left} {operator} {right})'
        if mnemonic == 'vnmul':
            expression = '-' + expression
        elif mnemonic == 'vnmls':
            expression = f'{expression} - {dest}'
        elif mnemonic in ('vmla', 'vmls'):
            expression = f'{dest} {"+" if mnemonic == "vmla" else "-"} {expression}'
        code = f'{dest} = {expression};'
    elif mnemonic in ('vneg', 'vabs'):
        rhs = f'-{operands[1]}' if mnemonic == 'vneg' else f'__builtin_fabsf({operands[1]})'
        code = f'{dest} = {rhs};'
    elif mnemonic == 'vcvt':
        types = op.split('.')[1:]
        rhs = operands[1]
        if types == ['f32', 'u32']:
            expression = f'(float)to_bits({rhs})'
        elif types == ['f32', 's32']:
            expression = f'(float)(int32_t)to_bits({rhs})'
        elif types == ['s32', 'f32']:
            expression = f'from_bits(as_signed_word({rhs}))'
        elif types == ['u32', 'f32']:
            expression = f'from_bits(as_unsigned_word({rhs}))'
        else:
            raise ValueError(types)
        code = f'{dest} = {expression};'
    elif mnemonic in ('vcmp', 'vcmpe'):
        operand = '0.0f' if operands[1] == '#0' else operands[1]
        code = (f'fn = {dest} < {operand}; fz = {dest} == {operand}; '
                f'fv = __builtin_isunordered({dest}, {operand}); fc = fv || {dest} >= {operand};')
    elif mnemonic == 'vmrs':
        code = 'n = fn; z = fz; c = fc; v = fv;'
    elif mnemonic in ('mov', 'movs', 'movw', 'mvn'):
        rhs = val(operands[1])
        code = f'{dest} = {"~" if mnemonic == "mvn" else ""}{rhs};'
        if mnemonic == 'movs':
            code += f' set_nz(regs, {dest});'
    elif mnemonic in ('lsl', 'lsr', 'asr', 'lsls', 'lsrs', 'asrs'):
        source, amount = operands[1:] if len(operands) == 3 else (dest, operands[1])
        direction = mnemonic[:3]
        code = f'{dest} = {direction}({val(source)}, {val(amount)});'
        if mnemonic.endswith('s'):
            code = f'{dest} = shift_flags(regs, {val(source)}, {val(amount)}, {["lsl", "lsr", "asr"].index(direction)});'
    elif mnemonic == 'uxtb':
        code = f'{dest} = (uint8_t){val(operands[1])};'
    elif mnemonic in ('ubfx', 'bfc', 'bfi'):
        numeric = [int(x.lstrip('#'), 0) for x in operands[-2:]]
        low, width = numeric
        mask = (1 << width) - 1
        if mnemonic == 'ubfx':
            code = f'{dest} = ({val(operands[1])} >> {low}) & {mask:#x}u;'
        else:
            code = f'{dest} &= ~{mask << low:#x}u;'
            if mnemonic == 'bfi':
                code += f' {dest} |= ({val(operands[1])} & {mask:#x}u) << {low};'
    elif mnemonic == 'umull':
        code = (f'{{ const uint64_t product = (uint64_t){val(operands[2])} * {val(operands[3])}; '
                f'{dest} = (uint32_t)product; {register(operands[1])} = (uint32_t)(product >> 32); }}')
    elif mnemonic in ('cmp', 'cmn', 'tst'):
        rhs = val(', '.join(operands[1:]))
        function = {'cmp': 'subtract', 'cmn': 'add', 'tst': None}[mnemonic]
        code = f'{function}(regs, {dest}, {rhs});' if function else f'set_nz(regs, {dest} & {rhs});'
    elif mnemonic in ('add', 'adds', 'addw', 'rsb', 'sub', 'subs', 'mul', 'and', 'ands', 'orr', 'orrs', 'bic', 'bics'):
        left, right = (dest, val(operands[1])) if len(operands) == 2 else (val(operands[1]), val(', '.join(operands[2:])))
        if mnemonic == 'rsb':
            left, right = right, left
        if mnemonic == 'add' and operands[-1] == 'pc':
            code = f'{dest} = (uintptr_t)coefficients + ({dest} + {address + 4 - table});'
        elif mnemonic in ('adds', 'subs'):
            function = 'add' if mnemonic == 'adds' else 'subtract'
            code = f'{dest} = {function}(regs, {left}, {right});'
        else:
            operator = {'add': '+', 'addw': '+', 'rsb': '-', 'sub': '-', 'mul': '*', 'and': '&',
                        'orr': '|', 'bic': '& ~'}[mnemonic.rstrip('s')]
            code = f'{dest} = {left} {operator} {right};'
            if mnemonic.endswith('s'):
                code += f' set_nz(regs, {dest});'
    else:
        raise ValueError(f'unsupported {address:#x}: {op} {arg}')

    return f'if ({CONDITIONS[condition]}) {{ {code} }}' if condition else code


def generate(slot):
    name, folder, table, digest, labels, defaults = MODELS[slot]
    stock = f'REVB/{slot:02}_{name}.bin'
    blob = (build.STOCK / stock).read_bytes()
    if hashlib.sha256(blob).hexdigest() != digest:
        raise ValueError(f'{stock} changed')
    _, init, process, _, _ = struct.unpack_from('<5I', blob)
    init, process = init & ~1, process & ~1
    rows = disassemble(blob)
    replacements = {}
    if slot != 10:
        marker, = (address for address, (op, arg, _) in rows.items()
                   if op == 'movw' and arg == 'r6, #0x801')
        branch, = (address for address, (op, arg, _) in rows.items()
                   if marker < address < marker + 70 and op == 'bne')
        first = int(rows[branch][1], 16)
        replacements[first] = (branch + 2, 'initialize_reverb_wave((float*)r5);')
    if slot == 9:
        # The two pitch-shifter calls use a constant octave offset. Keep the
        # resulting phase step exactly: 1 - pow(2, 12 / 12) = -1.
        replacements[0x4BC88] = (0x4BCBC, 's0 = -1.0f;')
    functions = reachable_functions(rows, init, process, replacements)
    output = build.CUSTOM / folder
    output.mkdir(exist_ok=True)

    data = struct.unpack_from(f'<{(BASE + len(blob) - table) // 4}I', blob, table - BASE)
    coefficient_lines = ['    ' + ', '.join(f'{word:#010x}u' for word in data[i:i + 6]) + ','
                         for i in range(0, len(data), 6)]
    text = [
        f'/* Generated by Tools/effects/regenerate_reverb.py from {stock}. */',
        '#include "ampero_effect.h"',
        '#pragma clang fp contract(off)',
        '#include "../reverb_arithmetic.h"',
        *(['#include "../reverb_wave.h"'] if replacements else []),
        '',
        'static uint8_t state[0x260] __attribute__((aligned(4)));',
        'static const uint32_t coefficients[] = {',
        *coefficient_lines,
        '};',
        '',
        *(f'static void f{entry:x}(Registers *regs);' for entry in sorted(functions)),
        '',
    ]
    for entry, instructions in sorted(functions.items()):
        text.extend((f'static void f{entry:x}(Registers *regs)', '{'))
        targets = {
            int(arg.split(',')[-1].strip(), 16)
            for op, arg in instructions.values()
            if op_and_condition(op)[0] in ('b', 'cbz')
        } | {
            arg[0] for op, arg in instructions.values() if op == 'cold_wave'
        }
        for address, (op, arg) in sorted(instructions.items()):
            if address in targets:
                text.append(f'L{address:x}:')
            code = emit(address, op, arg, blob, table)
            if code.strip() != ';' or address in targets:
                text.append(f'    {code} /* {address:x}: {op} {arg} */'.replace('  */', ' */'))
        text.extend(('}', ''))
    text.extend((
        'static void init(uint16_t *knobs, uint16_t *tap)',
        '{',
        '    Word stack[192];',
        '    Registers registry = {0};',
        '    Registers *regs = &registry;',
        '    r0 = (uintptr_t)knobs;',
        '    r1 = (uintptr_t)tap;',
        '    r13 = (uintptr_t)&stack[188];',
        f'    f{init:x}(regs);',
        '}',
        '',
        'static void process(float *data, uint16_t count, volatile uint16_t *knobs,',
        '                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)',
        '{',
        '    Word stack[192];',
        '    Registers registry = {0};',
        '    Registers *regs = &registry;',
        '    r0 = (uintptr_t)data;',
        '    r1 = count;',
        '    r2 = (uintptr_t)knobs;',
        '    r3 = (uintptr_t)bypass;',
        '    r13 = (uintptr_t)&stack[188];',
        '    stack[188] = (uintptr_t)on;',
        '    stack[189] = (uintptr_t)tap;',
        '    stack[190] = (uintptr_t)extra;',
        f'    f{process:x}(regs);',
        '}',
        '',
        'AMPERO_EFFECT(init, process);',
        '',
    ))
    source = f'{folder}.c'
    (output / source).write_text('\n'.join(text))
    maximums = (100,) * (len(labels) - 1) + (1,)
    meta = {'name': name, 'groups': ['REVB'], 'sources': [source], 'rewrite_of': stock,
            'params': [dict(name=label, max=maximum, default=default)
                       for label, maximum, default in zip(labels, maximums, defaults)]}
    (output / 'effect.json').write_text(json.dumps(meta, indent=2) + '\n')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('slots', nargs='*', type=int)
    args = parser.parse_args()
    for slot in args.slots or MODELS:
        generate(slot)
