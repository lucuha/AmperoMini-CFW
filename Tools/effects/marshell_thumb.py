"""Emit scalar Thumb and VFP operations as C for stock effect transcriptions."""

import re

CONDITION = {
    'eq': 'z', 'ne': '!z', 'ge': 'n == v', 'lt': 'n != v',
    'gt': '!z && n == v', 'le': 'z || n != v',
    'hs': 'c', 'cs': 'c', 'lo': '!c', 'cc': '!c',
    'hi': 'c && !z', 'ls': '!c || z',
    'mi': 'n', 'pl': '!n', 'vs': 'v', 'vc': '!v',
}
MEMORY_TYPES = {
    'ldr': 'AliasWord', 'ldrh': 'uint16_t', 'ldrb': 'uint8_t',
    'ldrsh': 'int16_t', 'ldrsb': 'int8_t',
    'str': 'AliasWord', 'strb': 'uint8_t', 'strh': 'uint16_t',
    'vldr': 'float', 'vstr': 'float',
}
FLOAT_OPS = {'vmul': '*', 'vnmul': '*', 'vadd': '+', 'vsub': '-', 'vdiv': '/'}
SIMPLE_INTEGERS = {'and': '&', 'orr': '|', 'eor': '^', 'mul': '*'}
OPCODES = {
    'push', 'pop', 'sub', 'subs', 'subw', 'rsb', 'rsbs', 'add', 'adds', 'addw', 'mov', 'movs',
    'movw', 'movt', 'mvn', 'cmp', 'cmn', 'tst', 'b', 'cbz', 'cbnz',
    'bl', 'vpush', 'vpop', 'vmov', 'vmla', 'vmls', 'vnmla', 'vnmls',
    'vneg', 'vabs', 'vsqrt', 'vcvt', 'vcmp', 'vcmpe', 'vmrs', 'vstmia',
    'nop', 'bx', 'ldrd', 'strd', 'lsrs', 'lsls', 'asrs', 'lsl', 'lsr', 'asr',
    'bic', 'uxth', 'uxtb', 'sxth', 'sxtb', 'udiv', 'mls',
} | MEMORY_TYPES.keys() | FLOAT_OPS.keys() | SIMPLE_INTEGERS.keys()
REGISTER = re.compile(r'(?:r\d+|lr|sp)')
ADDRESS = re.compile(r'\[(\w+)(?:, (.*))?\](!)?')


def split_args(argument):
    return re.split(r',\s*(?![^\[\{]*[\]\}])', argument)


def immediate(operand):
    operand = operand.strip()
    if operand.startswith('#'):
        return operand[1:]
    if ', lsl #' in operand:
        register, shift = operand.split(', lsl #')
        return f'((uint32_t){register} << {shift})'
    if ', lsr #' in operand:
        register, shift = operand.split(', lsr #')
        return f'((uint32_t){register} >> {shift})'
    if ', asr #' in operand:
        register, shift = operand.split(', asr #')
        return f'((uint32_t)((int32_t){register} >> {shift}))'
    return operand


def opcode_and_condition(op):
    mnemonic = op.split('.')[0]
    if mnemonic not in OPCODES and mnemonic[-2:] in CONDITION and mnemonic[:-2] in OPCODES:
        return mnemonic[:-2], CONDITION[mnemonic[-2:]]
    return mnemonic, None


def memory_access(address, mnemonic, parts, literal, fword):
    double = mnemonic in ('ldrd', 'strd')
    operand_index = 2 if double else 1
    match = ADDRESS.fullmatch(parts[operand_index])
    if not match:
        raise ValueError(f'Unsupported address at {address:#x}: {parts}')
    base, raw_offset, writeback = match.groups()
    offset = immediate(raw_offset or '#0')
    dest = parts[0]
    if base == 'pc':
        pool = ((address + 4) & ~3) + int(offset, 0)
        value = fword(pool) if mnemonic == 'vldr' else literal(pool)
        return f'{dest} = {value};'
    if double:
        first, second = dest, parts[1]
        value = f'const uintptr_t pair = {base} + ({offset});'
        if mnemonic == 'ldrd':
            value += f' {first} = *(const AliasWord *)pair; {second} = *(const AliasWord *)(pair + 4);'
        else:
            value += f' *(AliasWord *)pair = {first}; *(AliasWord *)(pair + 4) = {second};'
        line = f'{{ {value} }}'
    else:
        access = f'*({MEMORY_TYPES[mnemonic]} *)({base} + ({offset}))'
        line = f'{access} = {dest};' if mnemonic.startswith(('str', 'vstr')) else f'{dest} = {access};'
    if writeback:
        line += f' {base} += {offset};'
    if len(parts) > operand_index + 1:
        line += f' {base} += {immediate(parts[-1])};'
    return line


def emit_instruction(address, op, arg, literal, fword, calls):
    """Translate one instruction while rejecting unsupported forms."""
    mnemonic, condition = opcode_and_condition(op)
    parts = split_args(arg)
    dest = parts[0]
    if mnemonic in ('vpush', 'push', 'vpop', 'nop') or mnemonic.startswith('it'):
        line = ';'
    elif mnemonic == 'pop':
        line = 'return;' if arg.endswith('pc}') else ';'
    elif mnemonic == 'bx' and arg == 'lr':
        line = 'return;'
    elif mnemonic in MEMORY_TYPES or mnemonic in ('ldrd', 'strd'):
        line = memory_access(address, mnemonic, parts, literal, fword)
    elif mnemonic == 'vmov':
        val = parts[1]
        if val.startswith('#'):
            val = val[1:] + ('f' if '.' in val else '.0f')
        elif dest.startswith('s') and REGISTER.fullmatch(val):
            val = f'from_bits({val})'
        elif REGISTER.fullmatch(dest) and val.startswith('s'):
            val = f'to_bits({val})'
        line = f'{dest} = {val};'
    elif mnemonic in FLOAT_OPS:
        sign = '-' if mnemonic == 'vnmul' else ''
        line = f'{dest} = {sign}({parts[1]} {FLOAT_OPS[mnemonic]} {parts[2]});'
    elif mnemonic in ('vmla', 'vmls', 'vnmla', 'vnmls'):
        operation = {'vmla': '+', 'vmls': '-', 'vnmla': '-', 'vnmls': '+'}[mnemonic]
        accumulator = f'-{dest}' if mnemonic.startswith('vn') else dest
        line = f'{dest} = {accumulator} {operation} ({parts[1]} * {parts[2]});'
    elif mnemonic in ('vneg', 'vabs', 'vsqrt'):
        functions = {'vneg': '-', 'vabs': '__builtin_fabsf', 'vsqrt': '__builtin_sqrtf'}
        line = f'{dest} = {functions[mnemonic]}({parts[1]});'
    elif mnemonic.startswith('vsel') and mnemonic[-2:] in CONDITION:
        line = f'{dest} = ({CONDITION[mnemonic[-2:]]}) ? {parts[1]} : {parts[2]};'
    elif mnemonic == 'vcvt':
        conversion = '.'.join(op.split('.')[1:])
        val = parts[1]
        if conversion == 'f32.u32':
            line = f'{dest} = (float)to_bits({val});'
        elif conversion == 'f32.s32':
            line = f'{dest} = (float)(int32_t)to_bits({val});'
        elif conversion == 's32.f32':
            line = f'{dest} = from_bits((uint32_t)truncate_signed({val}));'
        elif conversion == 'u32.f32':
            line = f'{dest} = from_bits(truncate_unsigned({val}));'
        else:
            raise ValueError(f'Unsupported conversion at {address:#x}: {op}')
    elif mnemonic in ('vcmp', 'vcmpe'):
        rhs = '0.0f' if parts[1] == '#0' else parts[1]
        line = (f'fn = ({dest} < {rhs}); fz = ({dest} == {rhs}); '
                f'fv = ({dest} != {dest} || {rhs} != {rhs}); fc = !fn;')
    elif mnemonic == 'vmrs':
        line = 'n = fn; z = fz; c = fc; v = fv;'
    elif mnemonic in ('mov', 'movs', 'movw', 'movt', 'mvn'):
        value = immediate(parts[1])
        if mnemonic == 'movt':
            value = f'(({dest} & 0xffffu) | ({value} << 16))'
        elif mnemonic == 'mvn':
            value = f'~(uint32_t)({value})'
        line = f'{dest} = {value};'
        if mnemonic == 'movs':
            line += f' z = ({dest} == 0); n = ((int32_t){dest} < 0);'
    elif mnemonic == 'udiv':
        line = f'{dest} = {parts[2]} ? (uint32_t){parts[1]} / (uint32_t){parts[2]} : 0u;'
    elif mnemonic == 'mls':
        line = f'{dest} = (uint32_t){parts[3]} - (uint32_t){parts[1]} * (uint32_t){parts[2]};'
    elif mnemonic in ('uxth', 'uxtb', 'sxth', 'sxtb'):
        typ = {'uxth': 'uint16_t', 'uxtb': 'uint8_t', 'sxth': 'int16_t', 'sxtb': 'int8_t'}[mnemonic]
        line = f'{dest} = ({typ}){parts[1]};'
    elif mnemonic in ('lsr', 'lsrs', 'lsl', 'lsls', 'asr', 'asrs') and len(parts) == 3 and parts[2].startswith('#'):
        source, shift = parts[1], int(parts[2][1:], 0)
        if not 1 <= shift <= 32:
            raise ValueError(f'Unsupported shift at {address:#x}: {arg}')
        left = mnemonic.startswith('lsl')
        typ = 'int32_t' if mnemonic.startswith('asr') else 'uint32_t'
        operator = '<<' if left else '>>'
        result = f'({typ}){source} {operator} {shift}' if shift < 32 else (
            f'((int32_t){source} < 0 ? UINT32_MAX : 0)' if typ == 'int32_t' else '0')
        carry = 32 - shift if left else shift - 1
        line = f'{dest} = {result};'
        if mnemonic.endswith('s'):
            line = (f'c = ((uint32_t){source} >> {carry}) & 1; {line} '
                    f'z = ({dest} == 0); n = ((int32_t){dest} < 0);')
    elif mnemonic in ('add', 'adds', 'addw', 'sub', 'subs', 'subw', 'rsb', 'rsbs', 'bic') or mnemonic in SIMPLE_INTEGERS:
        left = parts[1] if len(parts) > 2 else dest
        right = immediate(', '.join(parts[2:]) if len(parts) > 2 else parts[1])
        operation = mnemonic[:3]
        if operation == 'rsb':
            left, right = right, left
            operation = 'sub'
        operator = {'add': '+', 'sub': '-', 'bic': '&', **SIMPLE_INTEGERS}[operation]
        if mnemonic == 'bic':
            right = f'~(uint32_t)({right})'
        line = f'{dest} = {left} {operator} ({right});'
        if mnemonic in ('adds', 'subs', 'rsbs'):
            line = f'flags_{operation}({left}, {right}, &n, &z, &c, &v); {line}'
    elif mnemonic in ('cmp', 'cmn'):
        operation = 'sub' if mnemonic == 'cmp' else 'add'
        line = f'flags_{operation}({dest}, {immediate(", ".join(parts[1:]))}, &n, &z, &c, &v);'
    elif mnemonic == 'tst':
        mask = immediate(', '.join(parts[1:]))
        line = f'z = (({dest} & ({mask})) == 0); n = ((int32_t)({dest} & ({mask})) < 0);'
    elif mnemonic in ('b', 'bl'):
        target = int(dest, 16)
        if mnemonic == 'b':
            line = f'goto L{target:x};'
        elif target in calls:
            line = calls[target]
        else:
            raise ValueError(f'Unmapped call {address:#x} -> {target:#x}')
    elif mnemonic in ('cbz', 'cbnz'):
        target = int(parts[1], 16)
        comparison = '==' if mnemonic == 'cbz' else '!='
        line = f'if ({dest} {comparison} 0) goto L{target:x};'
    elif mnemonic == 'vstmia' and len(parts) == 2 and re.fullmatch(r'\{s\d+\}', parts[1]):
        line = f'*(float *){dest.rstrip("!")} = {parts[1].strip("{}")};'
        if dest.endswith('!'):
            line += f' {dest[:-1]} += 4;'
    else:
        raise ValueError(f'Unsupported instruction at {address:#x}: {op} {arg}')
    if condition and line != ';':
        line = f'if ({condition}) {{ {line} }}'
    return f'L{address:x}: {line} /* 0x{address:05x}: {op} {arg} */'
