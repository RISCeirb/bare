/*
 * File: font.h
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-07-23 07:12:21 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#ifndef FONT_H 
#define FONT_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "board.h"
#include "hw.h"
#include "lib-herd.h"


typedef struct {
  uint8_t length;
  uint16_t px[16];
} FONT16_struct;

extern FONT16_struct FONT16_A;

void font_display (uint16_t *buffer, FONT16_struct *symbol);

#endif