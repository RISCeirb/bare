/*
 * File: main.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-03-31 06:19:11 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "main.h"


void main() {  
  gpio_set_bit(GPIOA, 0);
  gpio_set_bit(GPIOA, 1);
  SCRATCH->REG[0] = CPU_FREQ;
  SCRATCH->REG[1] = UART_BAUD_230400;

  gpio_set_bit(GPIOA, 0);
  uart_config(UART0, 1, 1, 1, 1, 0, UART_BAUD_230400);
  
  uart_send_array(UART0, "\nStart bare-metal software ...\n", 31);
  uart_send_array(UART0, "[OK] Initialization.\n", 21);

  char sconv[30];
  uint8_t ssize;

  ssize = sprintf(sconv, "[OK] Value: %u\n", 18);
  uart_send_array(UART0, sconv, ssize);

  while(!uart_status_idle(UART0));
  gpio_rst_bit(GPIOA, 0);

  // FLASH dump
  gpio_set_bit(GPIO_LED, PIN_LED3);
  uart_send_array(UART0, "Start FLASH dump.\n", 18);
  gpio_set_bit(GPIO_LED, PIN_LED4);
  uint32_t v_flash = 0x00400000;
  uint8_t p_fval[32];
  uint32_t v_fsize = 0x00000100;

  //dbg_uart_msg(UART0, "LED5", 4);
  gpio_set_bit(GPIO_LED, PIN_LED5);
  board_flash_init(SPI0);
  gpio_set_bit(GPIO_LED, PIN_LED6);
  //dbg_uart_msg(UART0, "LED6", 4);

  uart_send_array(UART0, "\n", 1);
  for (uint32_t i = 0; i < v_fsize; i = i + 8) {  
    board_flash_read1(SPI0, (v_flash + i), p_fval, 8);

    for (uint32_t b = 0; b < 8; b = b + 1) {
      uint8_t tmp8[3];
      sprintf(tmp8, "%02X ", *((p_fval + b)));
      uart_send_array(UART0, tmp8, 3);
    }

    uart_send_array(UART0, "\n", 1);  
  }
  gpio_set_bit(GPIO_LED, PIN_LED7);

  uart_send_array(UART0, "End FLASH dump.\n", 17);
  
  // Button/LED example for FPGA
  GPIO_BTN->ENO &= ~(1<<PIN_BTN0);
  uint8_t btn_on = 0;
  gpio_set_bit(GPIO_LED, PIN_LED0);
  gpio_set_bit(GPIO_LED, 1);
  while(1) {    
    if ((btn_on == 0) & ((GPIO_BTN->REG & (1<<PIN_BTN0)) != 0)) {
      btn_on = 1;
      gpio_set_bit(GPIO_LED, PIN_LED0);
      gpio_rst_bit(GPIO_LED, PIN_LED1);
      uart_send_array(UART0, "Button ON.\n", 11);      
    } else if ((btn_on != 0) & ((GPIO_BTN->REG & (1<<PIN_BTN0)) == 0)) {
      btn_on = 0;
      gpio_rst_bit(GPIO_LED, PIN_LED0);
      gpio_set_bit(GPIO_LED, PIN_LED1);
      uart_send_array(UART0, "Button OFF.\n", 12);
    }    
    while(!uart_status_idle(UART0));
  }

  //wait_cycle(5000);
}