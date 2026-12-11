/*
 * GNU application memory layout for the two MIMXRT1052 processors.
 * Preprocess with gcc -E -P -x c -I <target>/Project/Memory.
 * The existing memory_layout.h is the source of the fixed region addresses.
 *
 * Copyright 2016 Freescale Semiconductor, Inc.
 * Copyright 2016-2017 NXP
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this list
 * of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice, this
 * list of conditions and the following disclaimer in the documentation and/or
 * other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from this
 * software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
#include "memory_layout.h"

ENTRY(Reset_Handler)

#define REGION(label, addr, size) label : ORIGIN = addr, LENGTH = size
#define FX_CODE(id) REGION(id##_CODE, id##_ROM_start, id##_ROM_size)
#define FX_DATA(id) REGION(id##_DATA, id##_RAM_start, id##_RAM_size)
#define FX_SDRAM(id) REGION(id##_SDRAM, id##_MEMORY_start, id##_MEMORY_size)

MEMORY
{
    REGION(VECTORS, vort_start, vort_size)
    REGION(ITCM, Firmware_ROM_start, Firmware_ROM_size)
    FX_CODE(FX1)
    FX_CODE(FX2_DRV)
    FX_CODE(AMP)
    FX_CODE(NR)
    FX_CODE(IR_CAB)
    FX_CODE(EQ)
    FX_CODE(FX3_MOD)
    FX_CODE(DLY)
    FX_CODE(REVB)
    FX_CODE(LOOP)
#if AMPERO_MCU
    FX_CODE(DRUM)
    FX_CODE(Tuner)
#endif

    REGION(DTCM, Firmware_RAM_start, Firmware_RAM_size)
    FX_DATA(FX1)
    FX_DATA(FX2_DRV)
    FX_DATA(AMP)
    FX_DATA(NR)
    FX_DATA(IR_CAB)
    FX_DATA(EQ)
    FX_DATA(FX3_MOD)
    FX_DATA(DLY)
    FX_DATA(REVB)
    FX_DATA(LOOP)
#if AMPERO_MCU
    FX_DATA(DRUM)
    FX_DATA(Tuner)
#endif

    REGION(OCRAM, OCRAM_Start_Adders, OCRAM_TOTAL_SIZE)
    REGION(SDRAM, VOIDEO_MEMORY_start, VOIDEO_MEMORY_size)
    FX_SDRAM(ALGOR)
    FX_SDRAM(DLAY)
    FX_SDRAM(REVB)
    FX_SDRAM(LOOP)
#if AMPERO_MCU
    FX_SDRAM(DRUM)
    FX_SDRAM(TUNER_TAB)
    REGION(VRAM, LCD_VRAM_IN_SDRAM_Addr, LCD_VRAM_IN_SDRAM_Size)
#else
    FX_SDRAM(FX2_DRV)
    FX_SDRAM(FX1)
    FX_SDRAM(AMP)
#endif
}

/* The bootloader loads exactly two ranges: ITCM at 0, SDRAM at
 * 0x80000000. Payloads for other RAMs are staged in the SDRAM image,
 * and reset_c copies or zeros them using tables embedded in ITCM. */
PHDRS
{
    itcm PT_LOAD FLAGS(5);
    sdram PT_LOAD FLAGS(4);
    data PT_LOAD FLAGS(6);
    dma PT_LOAD FLAGS(6);
#if AMPERO_MCU
    vram PT_LOAD FLAGS(6);
#endif
}

#define ZERO_SECTION(section, region, inputs)          \
    section (NOLOAD) : { . = ALIGN(4); inputs . = ALIGN(4); } > region :NONE
#define FX_CODE_SECTION(id) ZERO_SECTION(id##_ROM, id##_CODE, *(id##_ROM))
#define FX_DATA_SECTION(id) ZERO_SECTION(id##_RAM, id##_DATA, *(id##_RAM))
#define FX_SDRAM_SECTION(id) ZERO_SECTION(id##_MEMORY_SDRAM, id##_SDRAM, *(id##_MEMORY_SDRAM))
#define ZERO_ENTRY(section) LONG(ADDR(section)); LONG(SIZEOF(section));
#define COPY_ENTRY(section) LONG(LOADADDR(section)); LONG(ADDR(section)); LONG(SIZEOF(section));

SECTIONS
{
    .vectors : { KEEP(*(.vectors)) } > VECTORS :itcm
    ASSERT(SIZEOF(.vectors) == 1024, "MIMXRT1052 vectors must occupy 1024 bytes")
    __Vectors_End = ADDR(.vectors) + SIZEOF(.vectors);
    __Vectors_Size = SIZEOF(.vectors);
    __VECTOR_TABLE = ADDR(.vectors);

    .text :
    {
        KEEP(*(.text.reset))
        *(.text .text.* .gnu.linkonce.t.*)
        *(i.* .rev16_text .revsh_text .rrx_text)
        *(.glue_7 .glue_7t .vfp11_veneer .v4_bx)
        KEEP(*(.init .fini))
        . = ALIGN(4);
        __copy_table_start = .;
        COPY_ENTRY(.data)
        COPY_ENTRY(.dma_init)
#if AMPERO_MCU
        COPY_ENTRY(.vram_init)
#endif
        __copy_table_end = .;
        __zero_table_start = .;
        ZERO_ENTRY(.bss)
        ZERO_ENTRY(.nam_bulk_bss)
        ZERO_ENTRY(.dma_bss)
        ZERO_ENTRY(FX1_ROM)
        ZERO_ENTRY(FX2_DRV_ROM)
        ZERO_ENTRY(AMP_ROM)
        ZERO_ENTRY(NR_ROM)
        ZERO_ENTRY(IR_CAB_ROM)
        ZERO_ENTRY(EQ_ROM)
        ZERO_ENTRY(FX3_MOD_ROM)
        ZERO_ENTRY(DLY_ROM)
        ZERO_ENTRY(REVB_ROM)
        ZERO_ENTRY(LOOP_ROM)
        ZERO_ENTRY(FX1_RAM)
        ZERO_ENTRY(FX2_DRV_RAM)
        ZERO_ENTRY(AMP_RAM)
        ZERO_ENTRY(NR_RAM)
        ZERO_ENTRY(IR_CAB_RAM)
        ZERO_ENTRY(EQ_RAM)
        ZERO_ENTRY(FX3_MOD_RAM)
        ZERO_ENTRY(DLY_RAM)
        ZERO_ENTRY(REVB_RAM)
        ZERO_ENTRY(LOOP_RAM)
        ZERO_ENTRY(ALGOR_MEMORY_SDRAM)
        ZERO_ENTRY(DLAY_MEMORY_SDRAM)
        ZERO_ENTRY(REVB_MEMORY_SDRAM)
        ZERO_ENTRY(LOOP_MEMORY_SDRAM)
#if AMPERO_MCU
        ZERO_ENTRY(DRUM_ROM)
        ZERO_ENTRY(Tuner_ROM)
        ZERO_ENTRY(DRUM_RAM)
        ZERO_ENTRY(Tuner_RAM)
        ZERO_ENTRY(DRUM_MEMORY_SDRAM)
        ZERO_ENTRY(TUNER_TAB_MEMORY_SDRAM)
        ZERO_ENTRY(.vram_bss)
        ZERO_ENTRY(.sdram_dma_bss)
#else
        ZERO_ENTRY(FX2_DRV_MEMORY_SDRAM)
        ZERO_ENTRY(FX1_MEMORY_SDRAM)
        ZERO_ENTRY(AMP_MEMORY_SDRAM)
#endif
        __zero_table_end = .;
#if !AMPERO_MCU
        /* Read-only NAM resampler data, loaded with the DSP ITCM image. */
        *(.nam_src_itcm)
#endif
    } > ITCM :itcm

    .ARM.extab : { *(.ARM.extab* .gnu.linkonce.armextab.*) } > ITCM :itcm
    .ARM.exidx :
    {
        __exidx_start = .;
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        __exidx_end = .;
    } > ITCM :itcm

#if !AMPERO_MCU
    /* Scratch executable: fully initialized by flex_overlay_load while muted,
     * not linked into the file-backed ITCM image. */
    .denoise_itcm (NOLOAD) :
    {
        *(.denoise_itcm)
    } > ITCM :NONE
#endif

    FX_CODE_SECTION(FX1)
    FX_CODE_SECTION(FX2_DRV)
    FX_CODE_SECTION(AMP)
    FX_CODE_SECTION(NR)
    FX_CODE_SECTION(IR_CAB)
    FX_CODE_SECTION(EQ)
    FX_CODE_SECTION(FX3_MOD)
    FX_CODE_SECTION(DLY)
    FX_CODE_SECTION(REVB)
    FX_CODE_SECTION(LOOP)
#if AMPERO_MCU
    FX_CODE_SECTION(DRUM)
    FX_CODE_SECTION(Tuner)
#endif

    .rodata :
    {
#if AMPERO_MCU
        *(NonCacheable.init)
#endif
        *(.rodata .rodata.* .gnu.linkonce.r.* .constdata .constdata.* .conststring .conststring.*)
        . = ALIGN(4);
        __preinit_array_start = .;
        KEEP(*(.preinit_array))
        __preinit_array_end = .;
        __init_array_start = .;
        KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*)))
        KEEP(*(.init_array))
        __init_array_end = .;
        KEEP(*(SORT_BY_INIT_PRIORITY(.fini_array.*)))
        KEEP(*(.fini_array))
    } > SDRAM :sdram

    /* File-backed OCRAM, VRAM, and DTCM data. Place the init data before
     * any same-region NOLOAD input sections; boot-time LMAs are contiguous. */
    .dma_init :
    {
#if AMPERO_MCU
        *(NonCacheable2.init)
        *usb_phy.o(.data .data.* .sdata .sdata.*)
        *usb_osa_bm.o(.data .data.* .sdata .sdata.*)
        *usb_device_dci.o(.data .data.* .sdata .sdata.*)
        *usb_device_ehci.o(.data .data.* .sdata .sdata.*)
        *audio_speaker.o(.data .data.* .sdata .sdata.*)
        *usb_device_audio.o(.data .data.* .sdata .sdata.*)
        *usb_device_ch9.o(.data .data.* .sdata .sdata.*)
        *usb_device_descriptor.o(.data .data.* .sdata .sdata.*)
        *USBD_MIDI.o(.data .data.* .sdata .sdata.*)
#else
        *(NonCacheable.init)
#endif
        . = ALIGN(4);
    } > OCRAM AT> SDRAM :dma
#if AMPERO_MCU
    .vram_init : { *(NonCacheable3.init) . = ALIGN(4); } > VRAM AT> SDRAM :vram
#endif

    .data :
    {
        *(.data .data.* .gnu.linkonce.d.* .sdata .sdata.*)
        . = ALIGN(4);
    } > DTCM AT> SDRAM :data

#if AMPERO_MCU
    /* Place the 8 MiB GUI work buffer after the file-backed load addresses.
     * If it precedes the AT> SDRAM sections, it bloats the flash image. */
    ZERO_SECTION(.sdram_dma_bss, SDRAM, *(NonCacheable))
#endif

#if AMPERO_MCU
    /* Preserve the USB device's OCRAM placement from the MCU scatter file.
     * The USB-specific rules must precede the corresponding DTCM rules. */
    .dma_bss (NOLOAD) :
    {
        *(USB_RAM)
        *usb_phy.o(.bss .bss.* COMMON)
        *usb_osa_bm.o(.bss .bss.* COMMON)
        *usb_device_dci.o(.bss .bss.* COMMON)
        *usb_device_ehci.o(.bss .bss.* COMMON)
        *audio_speaker.o(.bss .bss.* COMMON)
        *usb_device_audio.o(.bss .bss.* COMMON)
        *usb_device_ch9.o(.bss .bss.* COMMON)
        *usb_device_descriptor.o(.bss .bss.* COMMON)
        *USBD_MIDI.o(.bss .bss.* COMMON)
        *(NonCacheable2 NoCacheRam.*)
        . = ALIGN(4);
    } > OCRAM :NONE
    ZERO_SECTION(.vram_bss, VRAM, *(NonCacheable3))
#else
    ZERO_SECTION(.dma_bss, OCRAM, *(NonCacheable NoCacheRam.*))
#endif
    ZERO_SECTION(.nam_bulk_bss, SDRAM, *(.nam_bulk_bss))
    ZERO_SECTION(.bss, DTCM, *(.bss .bss.* .sbss .sbss.* COMMON))
    FX_DATA_SECTION(FX1)
    FX_DATA_SECTION(FX2_DRV)
    FX_DATA_SECTION(AMP)
    FX_DATA_SECTION(NR)
    FX_DATA_SECTION(IR_CAB)
    FX_DATA_SECTION(EQ)
    FX_DATA_SECTION(FX3_MOD)
    FX_DATA_SECTION(DLY)
    FX_DATA_SECTION(REVB)
    FX_DATA_SECTION(LOOP)
#if AMPERO_MCU
    FX_DATA_SECTION(DRUM)
    FX_DATA_SECTION(Tuner)
#endif

    FX_SDRAM_SECTION(ALGOR)
    FX_SDRAM_SECTION(DLAY)
    FX_SDRAM_SECTION(REVB)
    FX_SDRAM_SECTION(LOOP)
#if AMPERO_MCU
    FX_SDRAM_SECTION(DRUM)
    FX_SDRAM_SECTION(TUNER_TAB)
#else
    FX_SDRAM_SECTION(FX2_DRV)
    FX_SDRAM_SECTION(FX1)
    FX_SDRAM_SECTION(AMP)
#endif

    __heap_start = HEAP_RAM_start;
    __heap_end = HEAP_RAM_start + HEAP_RAM_size;
    __stack_limit = STACK_RAM_start;
    __stack_top = STACK_RAM_start + STACK_RAM_size;
    PROVIDE(end = __heap_start);
    PROVIDE(_end = __heap_start);

    .ARM.attributes 0 : { KEEP(*(.ARM.attributes)) }
    /DISCARD/ : { *(.note.GNU-stack .gnu_debuglink .gnu.lto_*) }
}
