/*
 * File: font.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-07-23 07:12:31 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "font.h"

FONT16_struct FONT16_A = {
  .length = 8,
  .px = {
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111,
    0b1111111100001111
  }
};

void font_display (uint16_t *buffer, FONT16_struct *symbol) {
  
}
