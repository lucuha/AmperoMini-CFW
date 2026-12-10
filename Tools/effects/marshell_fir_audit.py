"""Fail-closed stock Thumb/FP checks for the Marshell family FIR substitutions."""

import re
import struct
import subprocess
import tempfile
from pathlib import Path

import build_effects as be
from marshell_thumb import emit_instruction, opcode_and_condition, split_args
from regenerate_fuzz import reachable_code

TAPS = 40
STEP = 4
COEFF_INDEX = 513
REGS = re.compile(r'\b(?:r\d+|s\d+|lr|sp|[fnzcv]|f[nzcv])\b')
# These two audited stock integer helpers do not write VFP registers or FPSCR.
MEM_CLOBBERS = set('r0 r1 r2 r3 r12 lr n z c v'.split())


def require(condition, detail):
    if not condition:
        raise ValueError(detail)


def branch_target(op, args):
    opcode, _ = opcode_and_condition(op)
    if opcode in ('b', 'bl', 'cbz', 'cbnz'):
        return int(split_args(args)[-1], 16)
    return None


def check_boundaries(rows, patches, end):
    """Require reachable instruction boundaries and forbid jumps into deleted code."""
    previous_resume = 0
    for start, (resume, *_) in sorted(patches.items()):
        require(start >= previous_resume, f'overlapping patch at {start:#x}')
        previous_resume = resume
        require(start in rows and resume in rows and start < resume,
                f'invalid patch bounds {start:#x}..{resume:#x}')
        for address, (op, args) in rows.items():
            target = branch_target(op, args)
            if target is not None and start < target < resume:
                require(start <= address < resume,
                        f'{address:#x} branches into patch {start:#x} at {target:#x}')
        # A patch entry must not consume an IT predicate set outside the window.
        previous = [op for address, (op, _) in rows.items() if address < start][-4:]
        require(not any(op.startswith('it') and len(op) - 1 > distance
                        for distance, op in enumerate(reversed(previous))),
                f'patch entry {start:#x} is predicated by a preceding IT')
    # Resolve the lexical fallthrough from the complete stock CFG, not from a
    # patched traversal that could accidentally turn an interior label into code.
    keys = sorted(rows)
    return dict(zip(keys, keys[1:] + [end]))


def word(blob, rom, address):
    return struct.unpack_from('<I', blob, address - rom)[0]


def pc_literal(blob, rom, row):
    address, op, arg = row
    dest, source = split_args(arg)
    match = re.fullmatch(r'\[pc, #(0x[0-9a-f]+|[0-9]+)\]', source)
    require(op.split('.')[0] == 'ldr' and match, f'expected PC literal load at {address:#x}')
    return dest, word(blob, rom, ((address + 4) & ~3) + int(match[1], 0))


def check_fir(blob, rom, rows, patch, stack, coefficient, coeff_register=None):
    start, (end, acc, offset) = patch
    require(0 <= offset and offset % 4 == 0 and offset + 4 * STEP <= stack,
            f'FIR scratch read at {start:#x} is outside the {stack:#x}-byte frame')
    block = [(addr, op, args) for addr, (op, args) in rows.items() if start <= addr < end]
    def op_arg(row):
        return row[1].removesuffix('.w'), row[2]

    def expect(condition):
        require(condition, f'unrecognized stock FIR pattern at {start:#x}..{end:#x}')

    expect(len(block) >= 6 + 2 * STEP + 1 + 11)
    # Shift the old history by four floats and seed the accumulator with s16.
    src, history = pc_literal(blob, rom, block[0])
    history_reg = split_args(block[3][2])[0]
    expect(src == 'r1' and [op_arg(row) for row in block[1:5]] == [
        ('movs', f'r2, #{(TAPS - STEP) * 4:#x}'), ('vmov.f32', f'{acc}, s16'),
        ('mov', f'{history_reg}, r1'), ('add', f'r0, {history_reg}, #{STEP * 4:#x}')
    ] and op_arg(block[5]) == ('bl', '0x300b2'))

    # Stock inserts the four contiguous stack samples in reverse order; the
    # mirrored ring stores them chronological and walks the coefficients backward.
    expected = []
    for index in range(STEP):
        stack_off = offset + 4 * index
        history_off = 4 * (STEP - 1 - index)
        expected.extend((
            ('vldr', f's0, [sp{f", #{stack_off}" if stack_off else ""}]'),
            ('vstr', f's0, [{history_reg}{f", #{history_off}" if history_off else ""}]'),
        ))
    setup = block[6:-11]
    table_loads = [row for row in setup if row[1].split('.')[0] == 'ldr']
    if coeff_register is None:
        expect(len(table_loads) == 1)
        coeff_register, value = pc_literal(blob, rom, table_loads[0])
        expect(value == coefficient)
    else:
        expect(not table_loads)
    expect(coeff_register != history_reg)
    setup = [op_arg(row) for row in setup if row not in table_loads]
    if setup and setup[-1] == ('nop', ''):
        setup.pop()
    expect(setup.count(('movs', f'r0, #{TAPS - 1:#x}')) == 1)
    setup.remove(('movs', f'r0, #{TAPS - 1:#x}'))
    expect(setup == expected)

    # Both versions round each product/add separately. The stock body consumes
    # two taps per iteration (index r0 and r0-1), starting at 39, ending at 0.
    loop = block[-11:]
    expect({op_arg(row) for row in loop[:2]} in (
        {('add', f'r1, {history_reg}, r0, lsl #2'), ('add', f'r2, {coeff_register}, r0, lsl #2')},
        {('add', f'r2, {history_reg}, r0, lsl #2'), ('add', f'r1, {coeff_register}, r0, lsl #2')},
    ))
    loads = {}
    for row in loop[2:6]:
        op, arg = op_arg(row)
        register, source = split_args(arg)
        expect(op == 'vldr' and register in ('s0', 's1', 's2', 's3'))
        loads[source] = register
    expect(set(loads) == {'[r1]', '[r2]', '[r1, #-4]', '[r2, #-4]'} and len(set(loads.values())) == 4)
    for row, displacement in ((loop[6], ''), (loop[9], ', #-4')):
        op, arg = op_arg(row)
        dest, left, right = split_args(arg)
        expect(op == 'vmla.f32' and dest == acc and
               {left, right} == {loads[f'[r1{displacement}]'], loads[f'[r2{displacement}]']})
    expect([op_arg(row) for row in loop[7:9]] == [
        ('subs', 'r0, r0, #0x2'), ('cmp', 'r0, #0xffffffff')
    ] and op_arg(loop[10]) == ('bgt', f'{loop[0][0]:#x}'))
    return history, coeff_register


def dependencies(address, op, args, calls):
    """Read-before-write and definite writes in the emitted scalar instruction."""
    _, condition = opcode_and_condition(op)
    line = emit_instruction(address, op, args, lambda _: '0u', lambda _: '0.0f', calls)
    statement = line.split(': ', 1)[1].split(' /* ', 1)[0]
    reads = set(REGS.findall(condition or ''))
    writes = set()
    if condition:
        statement = statement.partition(' { ')[2].removesuffix(' }')
    for piece in statement.split(';'):
        piece = piece.strip(' {}')
        # flags_add/flags_sub write through the four output pointers.
        flags = set(re.findall(r'&([nzcv])\b', piece))
        piece = re.sub(r'&[nzcv]\b', '', piece)
        assign = re.match(r'(\w+)\s*(\+=|=(?!=))\s*', piece)
        if assign and REGS.fullmatch(assign[1]):
            if assign[2] == '+=' and assign[1] not in writes:
                reads.add(assign[1])
            reads.update(set(REGS.findall(piece[assign.end():])) - writes)
            writes.add(assign[1])
        else:
            reads.update(set(REGS.findall(piece)) - writes)
        writes.update(flags)
    if op == 'bx' and args == 'lr':
        reads.add('lr')
    return reads, set() if condition else writes


def check_live_out(rows, patches, end, calls):
    next_instruction = check_boundaries(rows, patches, end)
    effects = {address: dependencies(address, op, args, calls)
               for address, (op, args) in rows.items()}
    for start, (resume, *result) in patches.items():
        # Include side effects of the skipped stock integer memory call.
        clobbered = set(MEM_CLOBBERS)
        for address, (_, writes) in effects.items():
            if start <= address < resume:
                clobbered.update(writes)
        supported = {result[0]} if result else set()
        pending = [(resume, clobbered - supported)]
        visited = {}
        while pending:
            address, live = pending.pop()
            live -= visited.setdefault(address, set())
            if not live:
                continue
            visited[address].update(live)
            if address in patches:
                target, *other_result = patches[address]
                reads, writes = ({'sp', 's16'}, {other_result[0]}) if other_result else (set(), set())
                successors = [target]
            else:
                op, args = rows[address]
                kind, cond = opcode_and_condition(op)
                reads, writes = effects[address]
                successors = []
                if kind in ('b', 'cbz', 'cbnz'):
                    successors.append(branch_target(op, args))
                terminates = (kind == 'b' or kind == 'pop' and args.endswith('pc}')
                              or kind == 'bx' and args == 'lr')
                if not terminates or cond:
                    successors.append(next_instruction[address])
            require(not reads.intersection(live), f'patch {start:#x}: dropped live-out '
                    f'{", ".join(sorted(reads & live))} first read at {address:#x}')
            pending.extend((target, live - writes) for target in successors)


def knob_reads(rows, base):
    """Replace only the six original, pinned loads from the knob array."""
    args = {}
    offsets = set()
    for address, (op, operands) in rows.items():
        if op.split('.')[0] != 'ldrh':
            continue
        match = re.fullmatch(rf'(r\d+), \[{base}(?:, #(0x[0-9a-f]+))?\]', operands)
        if match:
            offset = int(match[2] or '0', 16)
            require(offset not in offsets, f'unexpected duplicate knob load at {address:#x}')
            offsets.add(offset)
            args[operands] = (f'{match[1]} = ampero_bound_knob8(*(const volatile uint16_t *)({base} + {offset}));'
                              f' /* 0x{address:05x}: {op} {operands} */')
    require(offsets == set(range(0, 12, 2)), f'expected six knob fields loaded from {base}')
    require(sum(operands in args for _, operands in rows.values()) == len(args),
            f'overlapping operand match while guarding knob loads from {base}')
    return args


def audit(blob, rom, process_end, stack, table, table_end, state, resets, fir, calls):
    """Check the complete unmodified stock functions before emitting C."""
    _, init, process = struct.unpack_from('<3I', blob)
    init &= ~1
    process &= ~1
    with tempfile.TemporaryDirectory() as temp:
        binary, elf = Path(temp) / 'stock.bin', Path(temp) / 'stock.elf'
        binary.write_bytes(blob)
        subprocess.run([be.tool('llvm-objcopy'), '-I', 'binary', '-O', 'elf32-littlearm',
                        '--rename-section', '.data=.text,alloc,load,code,readonly',
                        str(binary), str(elf)], check=True)
        init_rows = dict(reachable_code(elf, init, process, {}, rom))
        proc_rows = dict(reachable_code(elf, process, process_end, {}, rom))

    frame = [(addr, args) for addr, (op, args) in proc_rows.items()
             if op.startswith('sub') and args.startswith('sp, #')]
    require(len(frame) == 1 and frame[0][0] < min(fir) and
            int(frame[0][1].split('#')[1], 0) == stack, 'stock scratch frame size mismatch')
    coeff = table + 4 * COEFF_INDEX
    require(table <= coeff < coeff + 4 * TAPS <= table_end <= rom + len(blob),
            'FIR coefficient table outside pinned stock LUT')
    require(len(resets) == len(fir) == 2, 'expected two reset and two process patches')
    histories = {}
    coeff_reg = None
    for reset, patch in zip(sorted(resets), sorted(fir.items())):
        resume, = resets[reset]
        prior = [row for addr, row in init_rows.items() if addr < reset][-2:]
        require(init_rows.get(reset) == ('bl', '0x3012c') and resume == reset + 4
                and ('movs', f'r1, #{TAPS * 4:#x}') in prior, f'invalid FIR reset at {reset:#x}')
        history, coeff_reg = check_fir(blob, rom, proc_rows, patch, stack, coeff, coeff_reg)
        histories[reset] = history
    input_history, output_history = sorted(histories.values())
    state_base, state_bytes = state
    require(input_history % 4 == output_history % 4 == 0
            and state_base <= input_history <= output_history - TAPS * 4
            and output_history + TAPS * 4 <= state_base + state_bytes,
            'stock FIR histories overlap or fall outside the allocated state')
    check_live_out(init_rows, resets, process, calls)
    check_live_out(proc_rows, fir, process_end, calls)
    return histories, knob_reads(init_rows, 'r0'), knob_reads(proc_rows, 'r2')
