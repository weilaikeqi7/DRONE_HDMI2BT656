ENTRY(Reset_Handler)
MEMORY
{
  FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 64K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 4K
}
__initial_sp = ORIGIN(RAM) + LENGTH(RAM);
__StackLimit = __initial_sp - 0x200;
SECTIONS
{
  .isr_vector : { KEEP(*(.isr_vector)) } > FLASH
  .text :
  {
    *(.text .text.* i.*)
    *(.rodata .rodata.* .constdata .constdata.*)
    . = ALIGN(4);
  } > FLASH
  .ARM.extab : { *(.ARM.extab* .gnu.linkonce.armextab.*) } > FLASH
  .ARM.exidx : { __exidx_start = .; *(.ARM.exidx* .gnu.linkonce.armexidx.*) __exidx_end = .; } > FLASH
  .data :
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data .data.* .RamFunc .RamFunc.*)
    . = ALIGN(4);
    _edata = .;
  } > RAM AT> FLASH
  _sidata = LOADADDR(.data);
  .bss (NOLOAD) :
  {
    . = ALIGN(4);
    _sbss = .;
    *(.bss .bss.* COMMON)
    . = ALIGN(4);
    _ebss = .;
  } > RAM
  .heap (NOLOAD) :
  {
    . = ALIGN(8);
    __heap_base = .;
    . += 0x200;
    __heap_limit = .;
  } > RAM
  ASSERT(__heap_limit <= __StackLimit, "RAM overlaps 512-byte stack")
  ASSERT(SIZEOF(.isr_vector) == 192, "Expected 48 vector entries")
  ASSERT(ADDR(.isr_vector) == 0, "Vector table must start at flash base")
  /DISCARD/ : { *(.arm_vfe_header .note.GNU-stack .comment) }
}
