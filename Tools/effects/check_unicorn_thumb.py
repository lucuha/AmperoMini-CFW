"""Verify that Unicorn's Thumb memory callbacks preserve IT execution."""

import sys

import unicorn as uc
from unicorn import arm_const as arm


def check():
    """Check taken/skipped predicated loads and stores with no-op observers."""
    # cmp r1,#0; it ne; ldrne/strne r2,[r0]; movs r3,#7; bx lr
    for name, opcode, event in (("read", "0268", uc.UC_HOOK_MEM_READ),
                                ("write", "0260", uc.UC_HOOK_MEM_WRITE)):
        for taken in (0, 1):
            cpu = uc.Uc(uc.UC_ARCH_ARM, uc.UC_MODE_THUMB)
            cpu.ctl_set_cpu_model(arm.UC_CPU_ARM_MAX)
            code, scratch, end = 0x1000, 0x2000, 0x1010
            cpu.mem_map(code, 0x2000)
            cpu.mem_write(code, bytes.fromhex("002918bf" + opcode + "07237047"))
            cpu.mem_write(scratch, b"\x55\x00\x00\x00")
            for reg, value in ((arm.UC_ARM_REG_R0, scratch), (arm.UC_ARM_REG_R1, taken),
                               (arm.UC_ARM_REG_R2, 123), (arm.UC_ARM_REG_LR, end | 1)):
                cpu.reg_write(reg, value)
            events = []
            cpu.hook_add(event, lambda *event: events.append(event[2]), begin=scratch, end=scratch + 3)
            cpu.emu_start(code | 1, end, timeout=250_000)
            cpsr_it = cpu.reg_read(arm.UC_ARM_REG_CPSR) & ((3 << 25) | (0x3F << 10))
            reg_expected = 0x55 if name == "read" and taken else 123
            memory_expected = 123 if name == "write" and taken else 0x55
            if (cpu.reg_read(arm.UC_ARM_REG_PC) != end or cpsr_it or
                    cpu.reg_read(arm.UC_ARM_REG_R2) != reg_expected or
                    cpu.reg_read(arm.UC_ARM_REG_R3) != 7 or
                    cpu.mem_read(scratch, 1)[0] != memory_expected or
                    events != [scratch] * taken):
                raise RuntimeError(
                    f"Unicorn {uc.__version__} changes Thumb execution with a {name} hook "
                    f"(predicate taken={bool(taken)}); install Tools/effects/requirements-regression.txt"
                )


if __name__ == "__main__":
    try:
        check()
    except (RuntimeError, uc.UcError) as error:
        sys.exit(str(error))
    print(f"Unicorn {uc.__version__}: Thumb memory hooks preserve IT state")
