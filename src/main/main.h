/*
 * File: main.h
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-04-24 06:02:32 pm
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
#define MODE_TIME   0
#define MODE_TEMP   1

#define MAC_BROAD           0x0000ffffffffffff
#define MAC_GENESYS_2       0x000000183e01e61a
#define MAC_NEXYS_A7_100T   0x000000183e046be8
#define IPV4_SRC            0xc0a80140 
#define IPV4_DST            0xc0a80110 

// ******************************
//        EXTERNAL VARIABLE
// ******************************

// ******************************
//           FUNCTION
// ******************************
void main();

#endif