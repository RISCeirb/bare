/*
 * File: script.ld
 * Created Date: 2023-03-31 02:52:02 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2023-05-10 08:26:38 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2023 HerdWare
 * -----
 * Description: 
 */


MEMORY
{
  BOOT     (rx)  : ORIGIN = 0x04000000, LENGTH = 0x00040000
  iROM     (rx)  : ORIGIN = 0x08000000, LENGTH = 0x00040000
  iRAM     (rwx) : ORIGIN = 0x0c000000, LENGTH = 0x00040000
}

STACK_SIZE  = 0x00003000;
BOOT_PC     = 0x00001000;

/* Section Definitions */
SECTIONS
{  
  /* Boot ROM */
  .boot :
  {
    *start.o(.rodata*);
    *start.o(.srodata*);
    *init.o(.rodata*);
    *init.o(.srodata*);
    . = BOOT_PC;
    KEEP(*start.o(.text*));
    *init.o(.text*);
    . = ALIGN(32);    /* PADDING END SECTION */
  } > BOOT

  /* Code and constants */
  .text :
  {
    _stext = . ;
    *(.rodata*);
    *(.srodata*);
    *(.text*);
    _etext = . ;
    _idata = . ;
    . = ALIGN(32);    /* PADDING END SECTION */
  } > iROM

  /* Initialized data */
  .data : AT ( ADDR (.text) + SIZEOF (.text) )
  {
    . = ALIGN(32);
    _sdata = . ;
    *(.data*);
    *(.sdata*);
    . = ALIGN(32);    /* PADDING END SECTION */
    _edata = . ;
  } > iRAM

  /* Unitialized data */
  .bss (NOLOAD) :
  {
    . = ALIGN(32);
    _sbss = . ;
    *(.bss*);
    *(.sbss*);
    *(COMMON);
    . = ALIGN(32);
    _ebss = . ;
  } > iRAM

  /* Stack */
  .stack (NOLOAD):
  {
    . = ALIGN(8);
    . = . + STACK_SIZE;
    . = ALIGN(8);
    _stack = . ;
  } > iRAM
}
