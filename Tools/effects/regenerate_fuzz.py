"""Regenerate scalar C transcriptions from pinned stock effect images."""

import hashlib
import json
import re
import struct
import subprocess
import tempfile
from pathlib import Path

import build_effects as be
from marshell_thumb import emit_instruction, opcode_and_condition, split_args

INSTRUCTION = re.compile(r'\s*([0-9a-f]+):\s+(?:[0-9a-f]{4} ?)+\s+\t(\S+)\s*(.*)')
VARIABLES = {
    'uintptr_t': r'r\d+|lr|sp',
    'float': r's\d+',
    'int': r'n|z|c|v|fn|fz|fc|fv',
}
FIR_COMPATIBLE_STACK_ARGUMENT = re.compile(r'(r\d+), \[sp, #0x(9c|84|d0|b8|64)\]')


def disassemble(elf, start, end, base):
    output = subprocess.check_output([
        be.tool('llvm-objdump'), '-D', '--triple=thumbv7em-none-eabi', '--mattr=+fp-armv8',
        f'--adjust-vma={base:#x}', f'--start-address={start-base:#x}',
        f'--stop-address={end-base:#x}', str(elf),
    ], text=True)
    for row in output.splitlines():
        match = INSTRUCTION.match(row)
        if match:
            address, op, annotated = match.groups()
            argument = re.split(r'[@<]', annotated, maxsplit=1)[0].strip()
            yield int(address, 16), op, argument


def reachable_code(elf, entry, end, replacements, base, tail_calls=()):
    """Walk the function's branches without treating constant pools as code."""
    pending = [entry]
    visited = {}
    while pending:
        start = pending.pop()
        if start in visited:
            continue
        if not entry <= start < end:
            raise ValueError(f'Branch {start:#x} outside {entry:#x}..{end:#x}')
        for address, op, args in disassemble(elf, start, end, base):
            if address in visited:
                break
            if address in replacements:
                target, statement = replacements[address]
                visited[address] = 'replacement', f'{statement} goto L{target:x};'
                pending.append(target)
                break
            visited[address] = op, args
            mnemonic, condition = opcode_and_condition(op)
            if mnemonic in ('b', 'cbz', 'cbnz'):
                target = int(split_args(args)[-1], 16)
                if mnemonic != 'b' or target not in tail_calls:
                    pending.append(target)
            terminates = (
                mnemonic == 'b' or
                (mnemonic == 'bx' and args == 'lr') or
                (mnemonic == 'pop' and args.endswith('pc}'))
            )
            if terminates and condition is None:
                break
        else:
            raise ValueError(f'Function at {entry:#x} falls through its end at {end:#x}')
    return sorted(visited.items())


def c_function_body(rows, calls, literal, fword, stack_args=None, tail_calls=None):
    statements = []
    for address, (op, args) in rows:
        label = f'L{address:x}: '
        stack_arg = FIR_COMPATIBLE_STACK_ARGUMENT.fullmatch(args)
        mnemonic, condition = opcode_and_condition(op)
        target = int(args, 16) if mnemonic == 'b' else None
        if tail_calls and target in tail_calls:
            statement = tail_calls[target] + ' return;'
            line = label + (f'if ({condition}) {{ {statement} }}' if condition else statement)
        elif stack_args and args in stack_args:
            line = label + stack_args[args]
        elif op == 'replacement':
            line = label + args
        elif stack_arg:
            register, offset = stack_arg.groups()
            argument = 'on' if offset in ('d0', 'b8', '64') else 'data'
            line = label + f'{register} = (uintptr_t){argument};'
        elif args.startswith('sp, #') and op.startswith(('add', 'sub')):
            continue
        else:
            line = emit_instruction(address, op, args, literal, fword, calls)
        statements.append(line)

    targets = {target for line in statements for target in re.findall(r'\bgoto (L[0-9a-f]+);', line)}
    code = '\n'.join(line.split('/*')[0] for line in statements)
    declarations = []
    for c_type, pattern in VARIABLES.items():
        registers = sorted(set(re.findall(rf'\b(?:{pattern})\b', code)))
        if registers:
            declarations.append('    ' + c_type + ' ' + ', '.join(f'{var} = 0' for var in registers) + ';')
    return '\n'.join(declarations), '\n'.join(
        line if line.split(': ', 1)[0] in targets else '    ' + line.split(': ', 1)[1]
        for line in statements
    )


def float_rows(name, rows):
    encoded = [value.hex() + 'f' for value in rows]
    if not all('0x' in value for value in encoded):
        raise ValueError(f'Non-finite data in {name}. Limit the table to the reachable lookup entries.')
    body = ''.join('    ' + ', '.join(encoded[i:i + 4]) + ',\n' for i in range(0, len(encoded), 4))
    return f'static const float {name}[] = {{\n{body}}};\n'


def word_rows(name, words):
    encoded = [f'{word:#010x}u' for word in words]
    body = ''.join('    ' + ', '.join(encoded[i:i + 8]) + ',\n' for i in range(0, len(encoded), 8))
    return f'static const uint32_t {name}[] = {{\n{body}}};\n'


def generate(name, source_slot, fx2_slot, table, end, digest, *,
             lut_words=256, state_words=64, fx3_slot=None, group='FX1', filename='fuzz.c',
             stack_words=0, stack_type='float', init_end=None, calls=None, params=None,
             stack_args=None, init_args=None, helpers=None, extra_tables=(), word_tables=(), header=None, tail_calls=None,
             process_replacements=None, init_replacements=None, output_root=None):
    params = params or [('Fuzz', 100, 80), ('Volume', 100, 40)]
    calls = dict(calls or {})
    helpers = helpers or {}
    tail_calls = tail_calls or {}
    for entry, (function, *_) in helpers.items():
        calls[entry] = f'{function}();'
    base = be.LEGACY_SLOTS[group][1]
    region = be.memory_map()[group]
    ram, ram_size = region['ram']
    if state_words * 4 > ram_size:
        raise ValueError(f'{name}: state overflows {group} RAM')
    image = (be.STOCK / group / f'{source_slot:02}_{name}.bin').read_bytes()
    actual_digest = hashlib.sha256(image).hexdigest()
    if actual_digest != digest:
        raise ValueError(f'{name}: stock image changed. Review the address map before regenerating.')
    _, init, process, _, _ = struct.unpack_from('<5I', image)

    tables = [('knob_curve', table, lut_words)] if lut_words else []
    tables.extend(extra_tables)
    table_code = ''.join(
        float_rows(label, struct.unpack_from(f'<{words}f', image, start - base))
        for label, start, words in tables
    )
    table_code += ''.join(
        word_rows(label, struct.unpack_from(f'<{words}I', image, start - base))
        for label, start, words in word_tables
    )
    tables.extend(word_tables)

    def literal(address):
        value, = struct.unpack_from('<I', image, address - base)
        if ram <= value < ram + state_words * 4:
            return f'(uintptr_t)((uint8_t *)state + {value - ram})'
        if ram <= value < ram + ram_size:
            raise ValueError(f'{name}: unmapped state reference {value:#x}')
        if region['sdram']:
            sdram, sdram_size = region['sdram']
            if sdram <= value < sdram + sdram_size:
                return f'((uintptr_t)AMPERO_SDRAM + {value - sdram})'
        for label, start, words in tables:
            if start <= value < start + words * 4:
                return f'(uintptr_t)((const uint8_t *){label} + {value - start})'
        return f'{value:#010x}u'

    def fword(address):
        bits, = struct.unpack_from('<I', image, address - base)
        value, = struct.unpack_from('<f', image, address - base)
        exact = value.hex()
        return exact + 'f' if '0x' in exact else f'from_bits({bits:#010x}u)'

    helper_code = []
    with tempfile.TemporaryDirectory() as work:
        path = Path(work)
        binary, elf = path / 'stock.bin', path / 'stock.elf'
        binary.write_bytes(image)
        subprocess.run([be.tool('llvm-objcopy'), '-I', 'binary', '-O', 'elf32-littlearm',
                        '--rename-section', '.data=.text,alloc,load,code,readonly',
                        str(binary), str(elf)], check=True)
        init_decls, init_body = c_function_body(
            reachable_code(elf, init & ~1, init_end or (process & ~1), init_replacements or {}, base, tail_calls),
            calls, literal, fword, init_args, tail_calls=tail_calls,
        )
        process_decls, process_body = c_function_body(
            reachable_code(elf, process & ~1, end, process_replacements or {}, base, tail_calls),
            calls, literal, fword, stack_args, tail_calls,
        )
        for entry, (function, stop, *helper_stack) in helpers.items():
            rows = reachable_code(elf, entry, stop, {}, base, tail_calls)
            declarations, body = c_function_body(rows, calls, literal, fword, tail_calls=tail_calls)
            scratch = (
                f'    float scratch[{helper_stack[0]}];\n    sp = (uintptr_t)scratch;\n'
                if helper_stack else ''
            )
            helper_code.append(f'static void {function}(void)\n{{\n{declarations}\n{scratch}{body}\n}}\n\n')

    include = f'#include "{header}"\n' if header else ''
    scratch = f'    {stack_type} scratch[{stack_words}];\n    sp = (uintptr_t)scratch;\n' if stack_words else ''
    code = f'''/* C transcription of {name}. Stock {group} SHA-256: {actual_digest} */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[{state_words}];

{include}{table_code}
{"".join(helper_code)}static void init(uint16_t *knob, uint16_t *tap)
{{
    (void)tap;
{init_decls}
    r0 = (uintptr_t)knob;
{init_body}
}}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{{
    (void)bypass;
    (void)tap;
    (void)extra;
{process_decls}
{scratch}    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
{process_body}
}}

AMPERO_EFFECT(init, process);
'''
    slots = [(group, source_slot)]
    if fx2_slot is not None:
        slots.append(('FX2_DRV', fx2_slot))
    if fx3_slot is not None:
        slots.append(('FX3_MOD', fx3_slot))
    target_root = be.CUSTOM if output_root is None else output_root
    for target_group, slot in slots:
        folder = target_root / f'{name.lower()}_{target_group.lower()}'
        folder.mkdir(exist_ok=True)
        if target_group == group:
            (folder / filename).write_text(code, encoding='utf-8')
        source = filename if target_group == group else f'../{name.lower()}_{group.lower()}/{filename}'
        metadata = {
            'name': name, 'groups': [target_group],
            'sources': [source],
            'rewrite_of': f'{target_group}/{slot:02}_{name}.bin',
            'params': [{'name': label, 'max': maximum, 'default': default} for label, maximum, default in params],
        }
        (folder / 'effect.json').write_text(json.dumps(metadata, indent=2) + '\n', encoding='utf-8')


def regenerate_fuzz():
    generate('FaceFuzz', 26, 5, 0x23E10, 0x23DAE,
             '3d64e0489c5c98bdae0d85d8ca2be355a369cfdf6e50175eea9e499979cb0404')
    generate('BendFuzz', 27, 6, 0x23DB4, 0x23D46,
             'fe62ff9bfe35697ec3f48bde61aeec411060c0515f294aef3e312a8e87576bf7')


if __name__ == '__main__':
    regenerate_fuzz()
