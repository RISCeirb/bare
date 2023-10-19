/*
 * File: main.h
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2023-10-18 06:40:35 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2023 HerdWare
 * -----
 * Description: 
 */


#ifndef MAIN_H 
#define MAIN_H

#include <stdint.h>
#include <stdio.h>
#include "lib-herd.h"
#include "flash_mx25l3233f.h"
#include "flash_s25fl128sag.h"
#include "rtc_mcp79410.h"
#include "sensor_adt7420.h"
#include "sensor_tcn75a.h"
#include "sensor_hdc1080.h"


// ******************************
//             MACRO
// ******************************

// ******************************
//        EXTERNAL VARIABLE
// ******************************

// ******************************
//           FUNCTION
// ******************************
void main();

#endif