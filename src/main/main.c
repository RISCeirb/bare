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

void main() {  
  HAL_uart_config(HAL_UART0, HAL_UART_ON, HAL_UART_D8, HAL_UART_PARITY_YES, HAL_UART_STOP_ONE, HAL_UART_LOOP_NO, HAL_UART_IRQ_RX_NO, HAL_UART_IRQ_TX_NO, HAL_UART_BAUD_230400);  
  HAL_uart_tx_array(HAL_UART0, "\nStart bare-metal software ...\n", 31);
  __HAL_uart_tx_wait_idle(HAL_UART0); 

  while(1) {
    
  }
}
