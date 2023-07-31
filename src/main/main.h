/*
 * File: main.h
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2023-07-30 09:29:19 am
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