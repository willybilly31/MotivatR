MEMORY {
 FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 128K
 RAM (rw) : ORIGIN = 0x20000000, LENGTH = 16K
}
SECTIONS {
 .vectors : { KEEP(*(.vectors)) } > FLASH
 .text : { *(.text*) *(.rodata*) } > FLASH
 .bss (NOLOAD) : { *(.bss*) *(COMMON) } > RAM
 .data : { *(.data*) } > RAM
 ASSERT(SIZEOF(.data) == 0, "Add startup data copying first")
 /DISCARD/ : { *(.ARM.exidx*) *(.ARM.extab*) }
}
