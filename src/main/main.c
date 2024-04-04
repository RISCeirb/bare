/*
 * File: main.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-04-03 08:21:01 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "main.h"

uint8_t pkt_udp[128];
uint8_t pkt_ipv4[128];

void main() {  
  gpio_pin_set(GPIOA, 0);
  gpio_pin_set(GPIOA, 1);
  SCRATCH->REG[0] = CPU_FREQ;
  SCRATCH->REG[1] = UART_BAUD_230400;

  gpio_pin_set(GPIOA, 0);
  uart_config(UART0, 1, 1, 1, 1, 0, UART_BAUD_230400);
  
  uart_send_array(UART0, "\nStart bare-metal software ...\n", 31);
  uart_send_array(UART0, "[OK] Initialization.\n", 21);

  char sconv[30];
  uint8_t ssize;

  ssize = sprintf(sconv, "[OK] Value: %u\n", 18);
  uart_send_array(UART0, sconv, ssize);

  while(!uart_status_idle(UART0));
  gpio_pin_rst(GPIOA, 0);

  // FLASH dump
  gpio_pin_set(GPIO_LED, PIN_LED3);
  uart_send_array(UART0, "Start FLASH dump.\n", 18);
  gpio_pin_set(GPIO_LED, PIN_LED4);
  uint32_t v_flash = 0x00400000;
  uint8_t p_fval[32];
  uint32_t v_fsize = 0x00000100;

  //dbg_uart_msg(UART0, "LED5", 4);
  gpio_pin_set(GPIO_LED, PIN_LED5);
  board_flash_init(SPI0);
  gpio_pin_set(GPIO_LED, PIN_LED6);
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
  gpio_pin_set(GPIO_LED, PIN_LED7);

  uart_send_array(UART0, "End FLASH dump.\n", 17);

  // Sensor config
  uint8_t error;
  uint8_t measure[12];
  adt7420_init(I2C0, 0x3);

  // ETH config
  eth_mac_init(ETH_MAC0, 0x000000183e046be8, ETH_FORMAT_DEFAULT);
  
  // Button/LED example for FPGA
  gpio_mode(GPIO_BTN, PIN_BTN0, GPIO_MODE_IN);
  uint8_t btn_on = 0;
  gpio_pin_set(GPIO_LED, PIN_LED0);
  gpio_pin_set(GPIO_LED, 1);
  while(1) {    
    if ((btn_on == 0) & (gpio_pin_read(GPIO_BTN, PIN_BTN0) != 0)) {
      btn_on = 1;
      gpio_pin_set(GPIO_LED, PIN_LED0);
      gpio_pin_rst(GPIO_LED, PIN_LED1);
      uart_send_array(UART0, "Button ON.\n", 11);      
    } else if ((btn_on != 0) & (gpio_pin_read(GPIO_BTN, PIN_BTN0) == 0)) {
      btn_on = 0;
      gpio_pin_rst(GPIO_LED, PIN_LED0);
      gpio_pin_set(GPIO_LED, PIN_LED1);
      uart_send_array(UART0, "Button OFF.\n", 12);
    }    
    while(!uart_status_idle(UART0));

    error = adt7420_read_temperature(I2C0, 0x3, (measure + 0));
    if (error) {
      dbg_uart_msg(UART0, "ERROR ADT", 9);
    }
    dbg_uart_mem_hex(UART0, (measure + 0), 2);
    dbg_uart_msg(UART0, "END ADT", 7);

    // ETH
    uint32_t pkt_size = 0;
    pkt_size = udp_ipv4_packet_format(pkt_udp, 0xc0a80040, 0xc0a80040, 1995, 1810, measure, 2);
    pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, 0xc0a80040, 0xc0a80040, pkt_udp, pkt_size);
    eth_mac_tx_frame(ETH_MAC0, 1, 0x0000ffffffffffff, 0x0800, pkt_ipv4, pkt_size);
  }

  //wait_cycle(5000);
}