/*
 * File: font.h
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-07-24 09:29:41 am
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
  const uint32_t length;
  const uint32_t height;
  volatile uint16_t *buffer;
  uint32_t wptr;
} FRAME_struct;

typedef struct {
  uint8_t length;
  uint16_t px[16];
} FONT16_struct;

extern FRAME_struct FRAME_1080p;

extern const uint8_t FONT16_PLAIN[16];
extern const uint8_t FONT16_ASCII[256][16]; 

void FONT16_separator (FRAME_struct *frame, uint16_t color_back, bool over_back);
void FONT16_display (FRAME_struct *frame, uint8_t *symbol, uint16_t color_back, uint16_t color_font, bool over_back);
#endif