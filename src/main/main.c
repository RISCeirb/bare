/*
 * File: main.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-09-05 09:27:19 am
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

  dbg_uart_string(UART_MAIN, "Send data...", false);
#if (BOARD_D32_N > 0)
  D32_0->DOUT = 0x55;
#endif

  dbg_uart_string(UART_MAIN, "Start loop...", false);
  while (1) {
    wait_cycle(20000);
  }
}
