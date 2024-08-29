/*
 * File: main.h
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-07-22 08:17:02 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#ifndef MAIN_H 
#define MAIN_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "board.h"
#include "hw.h"
#include "lib-herd.h"
#include "font.h"


// ******************************
//             MACRO
// ******************************
#define MAC_ADDR  0x000000183e046be8

// ******************************
//        EXTERNAL VARIABLE
// ******************************

// ******************************
//           FUNCTION
// ******************************
void main();

#endif