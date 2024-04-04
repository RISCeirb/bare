/*
 * File: main.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-04-04 03:25:11 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "main.h"

void scan7s_test() {
  SCAN7S0->CONFIG = 0x000004ff;
  SCAN7S0->CYCLE = 2000;
//  (uint32_t) (SCAN7S0->CONV[0]) = 0x00000000;
//  (uint32_t) (SCAN7S0->CONV[4]) =  0x04030201;
//  (volatile uint32_t) *((volatile uint32_t *) SCAN7S0->CONV[0]) = 0x00000000;
//  (volatile uint32_t) *((volatile uint32_t *) SCAN7S0->CONV[4]) = 0x04030201;
  *(((volatile uint32_t *) SCAN7S0->CONV) + 0) = 0x00000000;
  *(((volatile uint32_t *) SCAN7S0->CONV) + 1) = 0x04030201;

}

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

  //Scan7s
  scan7s_config(SCAN7S0, 0xff, 0, 0, 1, 2000);
  scan7s_write_c0_3_u32(SCAN7S0, 0x00000000);
  scan7s_write_c4_7_u32(SCAN7S0, 0x00000000);
  
  // Button/LED example for FPGA
  GPIO_BTN->ENO &= ~(1<<PIN_BTN0);
  GPIO_BTN->ENO &= ~(1<<PIN_BTN1);
  GPIO_BTN->ENO &= ~(1<<PIN_BTN2);
  GPIO_BTN->ENO &= ~(1<<PIN_BTN3);
  GPIO_BTN->ENO &= ~(1<<PIN_BTN4);
  uint8_t btn_on = 0;
  gpio_set_bit(GPIO_LED, PIN_LED0);
  gpio_set_bit(GPIO_LED, 1);

  uint64_t cold = read_cycle();
  uint64_t cnew = 0;
  uint8_t second = 0;
  uint8_t minute = 0;
  uint8_t hour = 0;
  uint8_t day = 0;
  uint8_t seg7[8];

  uint8_t btn[5];
  btn[0] = 0;
  btn[1] = 0;
  btn[2] = 0;
  btn[3] = 0;
  btn[4] = 0;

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

    cnew = read_cycle();
    if ((cnew > (cold + CPU_FREQ)) & ((cold < (cold + CPU_FREQ)) | ((cold > (cold + CPU_FREQ)) & (cnew < cold)))) {
      cold = cold + CPU_FREQ;
//    if ((cnew > (cold + 500)) & ((cold < (cold + 500)) | ((cold > (cold + 500)) & (cnew < cold)))) {
//      cold = cold + 500;

      if (second == 59) {
        second = 0;
        if (minute == 59) {
          minute = 0;
          if (hour == 23) {
            hour = 0;
            day = day + 1;
          } else {
            hour = hour + 1;
          }
        } else {
          minute = minute + 1;
        }
      } else {
        second = second + 1;
      }

      

      seg7[0] = second % 10;
      seg7[1] = second / 10;
      seg7[2] = minute % 10;
      seg7[3] = minute / 10;
      seg7[4] = hour % 10;
      seg7[5] = hour / 10;
      seg7[6] = day % 10;
      seg7[7] = day / 10;

//      SCRATCH->REG[0] ^= 0x1;
//      SCRATCH->REG[1] = second;
//      SCRATCH->REG[2] = minute;
//      SCRATCH->REG[3] = seg7[0];
//      SCRATCH->REG[4] = seg7[1];
//      SCRATCH->REG[5] = seg7[2];
//      SCRATCH->REG[6] = (seg7[0] << 0);
//      SCRATCH->REG[7] = (seg7[3] << 24) | (seg7[2] << 16) | (seg7[1] << 8) | (seg7[0] << 0);

      scan7s_write_c0_3_u32(SCAN7S0, (seg7[3] << 24) | (seg7[2] << 16) | (seg7[1] << 8) | (seg7[0] << 0));
      scan7s_write_c4_7_u32(SCAN7S0, (seg7[7] << 24) | (seg7[6] << 16) | (seg7[5] << 8) | (seg7[4] << 0));
//      *(((volatile uint32_t *) SCAN7S0->CONV) + 0) = (seg7[3] << 24) | (seg7[2] << 16) | (seg7[1] << 8) | (seg7[0] << 0);
//      *(((volatile uint32_t *) SCAN7S0->CONV) + 1) = (seg7[7] << 24) | (seg7[6] << 16) | (seg7[5] << 8) | (seg7[4] << 0);
    }

    if ((GPIO_BTN->REG & (1 << PIN_BTN0)) && !btn[0]) {
      btn[0] = 1;
      if (second == 59) {
        second = 0;
      } else {
        second = second + 1;
      }   
      seg7[0] = second % 10;
      seg7[1] = second / 10;
      scan7s_write_c0_3_u32(SCAN7S0, (seg7[3] << 24) | (seg7[2] << 16) | (seg7[1] << 8) | (seg7[0] << 0));
    } else if (!(GPIO_BTN->REG & (1 << PIN_BTN0))) {
      btn[0] = 0;
    }

    if ((GPIO_BTN->REG & (1 << PIN_BTN1)) && !btn[1]) {
      btn[1] = 1;
      if (minute == 59) {
        minute = 0;
      } else {
        minute = minute + 1;
      }   
      seg7[2] = minute % 10;
      seg7[3] = minute / 10;
      scan7s_write_c0_3_u32(SCAN7S0, (seg7[3] << 24) | (seg7[2] << 16) | (seg7[1] << 8) | (seg7[0] << 0));
    } else if (!(GPIO_BTN->REG & (1 << PIN_BTN1))) {
      btn[1] = 0;
    }

    if ((GPIO_BTN->REG & (1 << PIN_BTN2)) && !btn[2]) {
      btn[2] = 1;
      if (hour == 23) {
        hour = 0;
      } else {
        hour = hour + 1;
      }   
      seg7[4] = hour % 10;
      seg7[5] = hour / 10;
      scan7s_write_c4_7_u32(SCAN7S0, (seg7[7] << 24) | (seg7[6] << 16) | (seg7[5] << 8) | (seg7[4] << 0));
    } else if (!(GPIO_BTN->REG & (1 << PIN_BTN2))) {
      btn[2] = 0;
    }

    if ((GPIO_BTN->REG & (1 << PIN_BTN3)) && !btn[3]) {
      btn[3] = 1;
      if (day == 99) {
        day = 0;
      } else {
        day = day + 1;
      }   
      seg7[6] = day % 10;
      seg7[7] = day / 10;
      scan7s_write_c4_7_u32(SCAN7S0, (seg7[7] << 24) | (seg7[6] << 16) | (seg7[5] << 8) | (seg7[4] << 0));
    } else if (!(GPIO_BTN->REG & (1 << PIN_BTN3))) {
      btn[3] = 0;
    }
  }

  //wait_cycle(5000);
}