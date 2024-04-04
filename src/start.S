/*
 * File: start.S
 * Created Date: 2023-03-31 02:51:10 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-04-01 02:33:52 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


//#include "asm.h"


.section .rodata

.section .text
.globl _start
_start:
  la sp, _stack

  jal bare_init
  call main  

_end_trigger:
  li x10, 0x1c004000
  li x11, 31
  call	x1, gpio_pin_set

_end:
  j _end