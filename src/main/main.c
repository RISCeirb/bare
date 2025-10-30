/*
 * File: main.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-06-23 10:29:51 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#include "main.h"
#include "../../bench-isa/src/common/macro-c.h"

uint8_t a[4] = {5, 6, 7, 8};
uint8_t b[4] = {4, 3, 2, 1};
uint8_t add_res[4] = {9, 9, 9, 9};
uint8_t sub_res[4] = {1, 3, 5, 7};

uint32_t main () {

    HAL_uart_config(HAL_UART0, HAL_UART_ON, HAL_UART_D8, HAL_UART_PARITY_YES, HAL_UART_STOP_ONE, HAL_UART_LOOP_NO, HAL_UART_IRQ_RX_NO, HAL_UART_IRQ_TX_NO, HAL_UART_BAUD_230400);  
    HAL_uart_tx_array(HAL_UART0, "\nStart bare-metal software ...\n", 31);
    __HAL_uart_tx_wait_idle(HAL_UART0); 
    C_TMASK_INIT(4)

    for(int i=0; i<4; i++){
        a[i] = a[i] + b[i];
    }

    for (int i = 0; i < 4; i++) {
        char buf[64];
        int len = snprintf(buf, sizeof(buf),
            "a[%d]=%u, b[%d]=%u, add=%u, sub=%d\n",
            i, a[i], i, b[i], add_res[i], sub_res[i]);

        HAL_uart_tx_array(HAL_UART0, buf, len);
        __HAL_uart_tx_wait_idle(HAL_UART0);
    }

    C_TMASK_UP(1, a[0], add_res[0]);
    C_TMASK_UP(2, a[1], add_res[1]);
    C_TMASK_UP(3, a[2], add_res[2]);
    C_TMASK_UP(4, a[3], add_res[3]);

    return tmask;
} 

/*
void main() {  
  HAL_uart_config(HAL_UART0, HAL_UART_ON, HAL_UART_D8, HAL_UART_PARITY_YES, HAL_UART_STOP_ONE, HAL_UART_LOOP_NO, HAL_UART_IRQ_RX_NO, HAL_UART_IRQ_TX_NO, HAL_UART_BAUD_230400);  
  HAL_uart_tx_array(HAL_UART0, "\nStart bare-metal software ...\n", 31);
  __HAL_uart_tx_wait_idle(HAL_UART0); 

    uint8_t a[4] = {5, 6, 7, 8};
    uint8_t b[4] = {4, 3, 2, 1};
    uint8_t add_res[4] = {3, 1, 3, 1};
    uint8_t sub_res[4] = {2, 0, 2, 0};

    // Affichage des adresses des tableaux
    {
        char buf[128];
        int len = snprintf(buf, sizeof(buf),
            "Addr a: %p\nAddr b: %p\nAddr add_res: %p\nAddr sub_res: %p\n",
            (void*)a, (void*)b, (void*)add_res, (void*)sub_res);
        HAL_uart_tx_array(HAL_UART0, buf, len);
        __HAL_uart_tx_wait_idle(HAL_UART0);
    }


    HAL_uart_tx_array(HAL_UART0, "Init completed.\n", 17);
    __HAL_uart_tx_wait_idle(HAL_UART0);

    asm volatile(
        "vsetvli t0, x0, e8, m1\n"

        // Charger adresses avec addi, pas la !
        "addi t1, %0, 0\n"    // adresse de a → t1
        "addi t2, %1, 0\n"    // adresse de b → t2
        "addi t3, %2, 0\n"    // adresse add_res → t3
        "addi t4, %3, 0\n"    // adresse sub_res → t4


        "vle8.v v0, (t1)\n"
        "vle8.v v1, (t2)\n"

        "vadd.vv v2, v0, v1\n"
        "vsub.vv v3, v0, v1\n"

        "vse8.v v2, (t3)\n"
        "vse8.v v3, (t4)\n"

        :
        : "r"(a), "r"(b), "r"(add_res), "r"(sub_res)
        : "memory", "t0", "t1", "t2", "t3", "t4", "v0", "v1", "v2", "v3"
    );


    for (int i = 0; i < 4; i++) {
        char buf[64];
        int len = snprintf(buf, sizeof(buf),
            "a[%d]=%u, b[%d]=%u, add=%u, sub=%d\n",
            i, a[i], i, b[i], add_res[i], sub_res[i]);

        HAL_uart_tx_array(HAL_UART0, buf, len);
        __HAL_uart_tx_wait_idle(HAL_UART0);
    }


    // Affichage des adresses des tableaux
    {
        char buf[128];
        int len = snprintf(buf, sizeof(buf),
            "Addr a: %p\nAddr b: %p\nAddr add_res: %p\nAddr sub_res: %p\n",
            (void*)a, (void*)b, (void*)add_res, (void*)sub_res);
        HAL_uart_tx_array(HAL_UART0, buf, len);
        __HAL_uart_tx_wait_idle(HAL_UART0);
    }


    HAL_uart_tx_array(HAL_UART0, "Vector test completed.\n", 23);
    __HAL_uart_tx_wait_idle(HAL_UART0);


    // asm volatile (
    //     // --- Test 1 : vsetvli ---
    //     "vsetvli t0, x0, e32, m1\n"      // Configure VLmax, e32, LMUL=1
    //     // --- Test 2 : vsetivli ---
    //     "vsetivli t1, 8, e16, m2\n"      // VL=8 immédiat, e16, LMUL=2
    //     // --- Test 3 : vsetvl ---
    //     "li t2, 5\n"                     // t2 = VL demandé = 5
    //     "li t3, 0\n"                     // mul = 1, sew= 8 
    //     "vsetvl t4, t2, t3\n"       // VL = min(VL demandé, VLmax)
    //     :
    //     :
    //     : "t0", "t1", "t2", "t3", "t4"
    // );

    
    //asm volatile (
    //    "vsetivli zero, 4, e32, m1\n"   // Configure contexte vectoriel : VL=4, e32, LMUL=1
    //    "vadd.vi v1, v0, 2\n"           // v1 = v0 + 2 (addition immédiate)
    //    "vadd.vi v2, v0, 6\n"           // v1 = v0 + 2 (addition immédiate)
    //    "addi x0, x0, 0\n"
    //    "vsub.vv v3, v2, v1\n"          // v1 = v0 + 2 (addition immédiate)
    //    "vsetivli zero, 4, e16, m1\n"   // Configure contexte vectoriel : VL=4, e16, LMUL=1
    //    "vadd.vi v1, v0, 3\n"           
    //    "vadd.vi v2, v0, 5\n"    
    //    "addi x0, x0, 0\n"       
    //    "vsub.vv v3, v2, v1\n"          
    //    "vsetivli zero, 4, e8, m1\n"   // Configure contexte vectoriel : VL=4, e8, LMUL=1
    //    "vadd.vi v1, v0, 7\n"           // v1 = v0 + 2 (addition immédiate)
    //    "vadd.vi v2, v0, 8\n"           // v1 = v0 + 2 (addition immédiate)
    //    "addi x0, x0, 0\n"
    //    "vsub.vv v3, v2, v1\n"          // v1 = v0 + 2 (addition immédiate)
    //    :
    //    :
    //    : "v0", "v1"
    //);

    // Envoi des résultats sur UART
    // for (int i = 0; i < 4; i++) {
    //     char buf[64];
    //     sprintf(buf, "ADD[%d] = %d, SUB[%d] = %d\n", i, add_res[i], i, sub_res[i]);
    //     HAL_uart_tx_array(HAL_UART0, buf, 128);
    // }

}
*/