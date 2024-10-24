/*
 * File: main.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-10-24 08:54:31 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "main.h"

void main() {  
  uart_config(UART_MAIN, UART_ON, UART_D8, UART_PARITY_YES, UART_STOP_ONE, UART_IRQ_RX_NO, UART_IRQ_TX_NO, UART_BAUD_230400);  
  uart_tx_array(UART_MAIN, "\nStart bare-metal software ...\n", 31);
  __uart_tx_wait_idle(UART_MAIN); 

  PLIC->PRIORITY[1] = 0x00000001;
  PLIC->PRIORITY[2] = 0x00000002;
  PLIC->ENABLE[0] = 0x0000000f;

  advtimer_config(PADVTIMER0, 1, 100);
  advtimer_config(PADVTIMER1, 1, 200);

  wait_cycle(500);

  volatile uint32_t claim = PLIC->CONTEXT[0].CLAIM_COMP;

//  PLIC->PENDING[0] = 0;
//  PLIC->RESERVED0[0] = 0;
//  PLIC->TRIGGER[1] = 0x01010101;
//  PLIC->RESERVED1[0] = 0;
//  PLIC->ENABLE[0] = 0;
//  PLIC->RESERVED2[14335] = 0;

  wait_cycle(20);

  PLIC->CONTEXT[0].CLAIM_COMP = claim;

//  volatile uint32_t PRIORITY[1024];
//  volatile uint32_t PENDING[32];
//  volatile uint32_t RESERVED0[224];
//  volatile uint8_t TRIGGER[1024];
//  volatile uint32_t RESERVED1[512];
//  volatile uint32_t ENABLE[507904];
//  volatile uint32_t RESERVED2[3800];

  while(1) {
    
  }
}
