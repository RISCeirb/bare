/*
 * File: main.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2023-10-19 07:37:21 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2023 HerdWare
 * -----
 * Description: 
 */


#include "main.h"


uint32_t aaa = 0xaabbccdd;
uint8_t tststr[11] = "OUAIRIDIOT\n";

uint32_t dma_a[8];
uint32_t dma_b[8];


uint8_t eth_data[21] = {
  'O', 'U', 'A', 'I', 'R', 'I', 'D', 'I', 'O', 'T', ' ', 'A', 'U', ' ', 'B', 'O', 'U', 'L', 'O', 'T', '!'
};

uint8_t eth_data2[11] = {
  'E', 'S', 'C', 'R', 'O', 'U', 'A', 'I', 'R', 'Y', '!'
};

uint8_t bytes_small[2] = {
  0x01, 0x00
};

uint8_t pkt_udp[128];
uint8_t pkt_ipv4[128];
uint8_t pkt2_udp[128];
uint8_t pkt2_ipv4[128];
// uint8_t pkth_ipv4[128];
// uint8_t pkth2_ipv4[128];
// uint8_t pkth3_ipv4[128];
uint8_t pktt_udp[128];
uint8_t pktt_ipv4[128];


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

  // PWM example 0
//  PWM0->PRE = 0;
//  PWM0->INV = 6;
//  PWM0->PERIOD = 9;
//  pwm_config(PWM0, 1);
//
//  PWM1->PRE = 1;
//  PWM1->INV = 6;
//  PWM1->PERIOD = 9;
//  pwm_config(PWM1, 1);
//
//  PWM2->PRE = 0;
//  PWM2->INV = 1;
//  PWM2->PERIOD = 9;
//  pwm_config(PWM2, 1);
//
//  PWM3->PRE = 0;
//  PWM3->INV = 24;
//  PWM3->PERIOD = 99;
//  pwm_config(PWM3, 1);
//
//  wait_cycle(1000);
//  pwm_config(PWM1, 0);

  // RGB example 0
  PWM0->PRE = 0;
  PWM0->INV = 24;
  PWM0->PERIOD = 99;
  pwm_config(PWM0, 1);

  PWM1->PRE = 0;
  PWM1->INV = 24;
  PWM1->PERIOD = 99;
  pwm_config(PWM1, 0);

  PWM2->PRE = 0;
  PWM2->INV = 24;
  PWM2->PERIOD = 99;
  pwm_config(PWM2, 0);

  PWM3->PRE = 0;
  PWM3->INV = 24;
  PWM3->PERIOD = 99;
  pwm_config(PWM3, 1);

  PWM4->PRE = 0;
  PWM4->INV = 24;
  PWM4->PERIOD = 99;
  pwm_config(PWM4, 1);

  PWM5->PRE = 0;
  PWM5->INV = 24;
  PWM5->PERIOD = 99;
  pwm_config(PWM5, 0);

//  uint32_t dma_init[2];
//  dma_init[0] = 1;
//  dma_init[1] = 0;
//
//  // DMA example 0 
//  dma_addr((uintptr_t) dma_a, (uintptr_t) dma_b, 8 * 4);
//  dma_data(dma_init, 1);
//  dma_config(DMA_START_ON, DMA_RW_W, DMA_SIZE_64, DMA_MMODE_DATA, DMA_SMODE_MILK);
//
//  // DMA example 1 
//  dma_addr((uintptr_t) dma_b, (uintptr_t) dma_a, 8 * 4);
//  dma_data(dma_init, 1);
//  dma_config(DMA_START_ON, DMA_RW_W, DMA_SIZE_32, DMA_MMODE_DATA, DMA_SMODE_MILK);
//
//  // DMA example 2 
//  dma_addr((uintptr_t) dma_b, (uintptr_t) &dma_a[0], 5 * 4);
//  dma_data(dma_init, 1);
//  dma_config(DMA_START_ON, DMA_RW_W, DMA_SIZE_64, DMA_MMODE_DATA, DMA_SMODE_MILK);

//  // SRAM 8 bits
//  uart_send_array(UART0, "Start SRAM8.\n", 13);
//  volatile uint8_t* p_sram8 = (uint8_t*) 0x80000000;
//  uint8_t sram8_rdata[4];
//  char sram8_sconv[12];
//
//  *p_sram8 = 0x43;
//
//  sram8_rdata[0] = *p_sram8;
//  sram8_rdata[1] = *(p_sram8 + 1);
//  sram8_rdata[2] = *(p_sram8 + 2);
//  sram8_rdata[3] = *(p_sram8 + 3);
//
//  uart_send_array(UART0, "SRAM8 on:\n", 10);
//  for (int i = 0; i < 4; i = i + 1) {
//    sprintf(sram8_sconv, "%02X ", *((sram8_rdata + i)));
//    uart_send_array(UART0, sram8_sconv, 3);
//  }  
//  uart_send_array(UART0, "\nSRAM8 off.\n", 12);
//
//  // SRAM 32 bits
//  uart_send_array(UART0, "Start SRAM32.\n", 14);
//  volatile uint32_t* p_sram32 = (uint32_t*) 0x80000000;
//  uint32_t sram32_rdata[4];
//  char sram32_sconv[12];
//
//  *p_sram32 = 0xab121810;
//
//  SCRATCH->REG[3] = *p_sram32;
//  SCRATCH->REG[4] = *p_sram32;
//
//  sram32_rdata[0] = *p_sram32;
//  sram32_rdata[1] = *(p_sram32 + 1);
//  sram32_rdata[2] = *(p_sram32 + 2);
//  sram32_rdata[3] = *(p_sram32 + 3);
//
//  uart_send_array(UART0, "SRAM32 on:\n", 11);
//  for (int i = 0; i < 16; i = i + 1) {
//    sprintf(sram32_sconv, "%02X ", *(((uint8_t *) sram32_rdata) + i));
//    uart_send_array(UART0, sram32_sconv, 3);
//  }  
//  uart_send_array(UART0, "\nSRAM32 off.\n", 13);

  // ASRAM dump
//  uart_send_array(UART0, "Start ASRAM dump.\n", 18);
//  uint8_t* p_dump = (uint8_t*) 0x80000000;
//  uint32_t v_size = 0x00000800;
//
//  *((uint32_t*) 0x80000700) = 0x12345678;
//  *((uint16_t*) 0x80000600) = 0x0000;
//  *((uint8_t*) 0x80000680) = 0x00;
//  *((uint8_t*) 0x80000684) = 0x00;
//
//  for (uint32_t i = 0; i < v_size; i = i + 1) {
//    if ((i % 32) == 0) {
//      uart_send_array(UART0, "\n", 1);
//    }
//
//    uint8_t tmp8[3];
//
//    sprintf(tmp8, "%02X ", *((p_dump + i)));
//    uart_send_array(UART0, tmp8, 3);    
//  }
//
//  uart_send_array(UART0, "\nEnd ASRAM dump.\n", 17);


  // FLASH dump
//  gpio_set_bit(GPIO_LED, PIN_LED3);
//  uart_send_array(UART0, "Start FLASH dump.\n", 18);
//  gpio_set_bit(GPIO_LED, PIN_LED4);
//  uint32_t v_flash = 0x00400000;
//  uint8_t p_fval[32];
//  uint32_t v_fsize = 0x00000100;
//
//  //dbg_uart_msg(UART0, "LED5", 4);
//  gpio_set_bit(GPIO_LED, PIN_LED5);
//  #if defined(BOARD_NEXYS_A7_100T)
//    s25fl128sag_init(SPI0);
//  #else
//    mx25l3233f_init(SPI0);
//  #endif
//  gpio_set_bit(GPIO_LED, PIN_LED6);
//  //dbg_uart_msg(UART0, "LED6", 4);
//
//  uart_send_array(UART0, "\n", 1);
//  for (uint32_t i = 0; i < v_fsize; i = i + 8) {    
//    #if defined(BOARD_NEXYS_A7_100T)
//      s25fl128sag_read1(SPI0, (v_flash + i), p_fval, 8);
//    #else 
//      mx25l3233f_read1(SPI0, (v_flash + i), p_fval, 8);
//    #endif
//
//    for (uint32_t b = 0; b < 8; b = b + 1) {
//      uint8_t tmp8[3];
//      sprintf(tmp8, "%02X ", *((p_fval + b)));
//      uart_send_array(UART0, tmp8, 3);
//    }
//
//    uart_send_array(UART0, "\n", 1);  
//  }
//  gpio_set_bit(GPIO_LED, PIN_LED7);
//
//  uart_send_array(UART0, "End FLASH dump.\n", 17);

  // AXI4
//  uart_send_array(UART0, "Start AXI4.\n", 12);
//  volatile uint32_t* p_axi4 = (uint32_t*) 0x80000000;
//  uint32_t axi4_rdata[4];
//  char axi4_sconv[12];
//
//  *p_axi4 = 0xab121810;
//
//  SCRATCH->REG[3] = *p_axi4;
//  SCRATCH->REG[4] = *p_axi4;
//
//  axi4_rdata[0] = *p_axi4;
//  axi4_rdata[1] = *(p_axi4 + 1);
//  axi4_rdata[2] = *(p_axi4 + 2);
//  axi4_rdata[3] = *(p_axi4 + 3);
//
//  uart_send_array(UART0, "AXI4 on:\n", 9);
//  for (int i = 0; i < 16; i = i + 1) {
//    sprintf(axi4_sconv, "%02X ", *(((uint8_t *) axi4_rdata) + i));
//    uart_send_array(UART0, axi4_sconv, 3);
//  }  
//  uart_send_array(UART0, "\nAXI4 off.\n", 11);

  // Flash read
//  uint8_t flash_rdata[32];
//  char flash_sconv[12];
//
//  mx25l3233f_init(SPI0);
//  mx25l3233f_read1(SPI0, 0x00300000, flash_rdata, 32);
//  
//  uart_send_array(UART0, "Data on:\n", 9);
//  for (int i = 0; i < 32; i = i + 1) {
//    sprintf(flash_sconv, "%02X ", flash_rdata[i]);
//    uart_send_array(UART0, flash_sconv, 3);
//  }  
//  uart_send_array(UART0, "\nData off.\n", 11);
//  SCRATCH->REG[2] = (flash_rdata[3] << 24) | (flash_rdata[32] << 16) | (flash_rdata[1] << 8) | flash_rdata[0];
//
//  mx25l3233f_rdid(SPI0, flash_rdata);
//  for (int i = 0; i < 3; i = i + 1) {
//    sprintf(flash_sconv, "%02X ", flash_rdata[i]);
//    uart_send_array(UART0, flash_sconv, 3);
//  }  
//  uart_send_array(UART0, "\nData off.\n", 11);


  // Ethernet MAC
  uart_send_array(UART0, "ETH on:\n", 8);
  //eth_mac_init(ETH_MAC0, 0x000000183e0230d0, ETH_FORMAT_DEFAULT);
  eth_mac_init(ETH_MAC0, 0x000000183e046be8, ETH_FORMAT_DEFAULT);

  uint32_t pkt_size = 0;
  pkt_size = udp_ipv4_packet_format(pkt_udp, 0xc0a80040, 0xc0a8011d, 1810, 1810, "ESCROUAIRY", 10);
  pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, 0xc0a80040, 0xc0a8011d, pkt_udp, pkt_size);
  eth_mac_tx_frame(ETH_MAC0, 1, 0x0000ffffffffffff, 0x0800, pkt_ipv4, pkt_size);

  uint32_t pkt2_size = 0;
  pkt2_size = udp_ipv4_packet_format(pkt2_udp, 0xc0a80040, 0xc0a8011d, 1995, 1810, "OUAIRIDIOT AU BOULOT!", 21);
  pkt2_size = ipv4_packet_format(pkt2_ipv4, 0x11, 0xc0a80040, 0xc0a8011d, pkt2_udp, pkt2_size);
  eth_mac_tx_frame(ETH_MAC0, 1, 0x0000ffffffffffff, 0x0800, pkt2_ipv4, pkt2_size);

//  dbg_uart_mem_hex(UART0, pkt_ipv4, pkt_size);
//  dbg_uart_mem_hex(UART0, pkt2_ipv4, pkt2_size);
//  dbg_uart_mem_str(UART0, pkt2_ipv4, pkt2_size);

//  uint32_t pkth_size = 0;
//  pkth_size = ipv4_packet_header(pkth_ipv4);
//  dbg_uart_mem_hex(UART0, pkth_ipv4, pkth_size);
//
//  uint32_t pkth2_size = 0;
//  pkth2_size = ipv4_packet_header2(pkth2_ipv4);
//  dbg_uart_mem_hex(UART0, pkth2_ipv4, pkth2_size);
//
//  uint32_t pkth3_size = 0;
//  pkth3_size = ipv4_packet_header3(pkth3_ipv4);
//  dbg_uart_mem_hex(UART0, pkth3_ipv4, pkth3_size);

//  uint32_t pkth_size = 0;
//  pkth_size = ipv4_packet_format(pkth_ipv4, 0x11, 0xc0a80040, 0xc0a80040, 0, 0);
//  dbg_uart_mem_hex(UART0, pkth_ipv4, pkth_size);
//
//  uint32_t pkth2_size = 0;
//  pkth2_size = ipv4_packet_format(pkth2_ipv4, 0x11, 0xc0a80040, 0xc0a80040, bytes_small, 2);
//  dbg_uart_mem_hex(UART0, pkth2_ipv4, pkth2_size);  
//
//  uint32_t pkth3_size = 0;
//  pkth3_size = ipv4_packet_format(pkth3_ipv4, 0, 0, 0, bytes_small, 2);
//  dbg_uart_mem_hex(UART0, pkth3_ipv4, pkth3_size);
/*
  while (1) {
    eth_mac_tx_frame(ETH_MAC0, 1, 0x0000ffffffffffff, 21, eth_data, 21);  
    wait_cycle(CPU_FREQ);

  //  eth_mac_tx_frame(ETH_MAC0, 1, 0x0000cc15312f5319, eth_data, 23);
  //  wait_cycle(CPU_FREQ);

    eth_mac_tx_frame(ETH_MAC0, 1, 0x0000ffffffffffff, 11, eth_data2, 11);  
    wait_cycle(CPU_FREQ);
    eth_mac_tx_frame(ETH_MAC0, 1, 0x0000ffffffffffff, 0x0800, pkt_ipv4, pkt_size);  
    wait_cycle(CPU_FREQ);
    eth_mac_tx_frame(ETH_MAC0, 1, 0x0000ffffffffffff, 0x0800, pkt2_ipv4, pkt2_size);  
    wait_cycle(CPU_FREQ);

  //  eth_mac_tx_frame(ETH_MAC0, 1, 0x0000ffffffffffff, 0x0800, pkth_ipv4, pkth_size);  
  //  wait_cycle(CPU_FREQ);
  //  eth_mac_tx_frame(ETH_MAC0, 1, 0x0000ffffffffffff, 0x0800, pkth2_ipv4, pkth2_size);  
  //  wait_cycle(CPU_FREQ);
  //  eth_mac_tx_frame(ETH_MAC0, 1, 0x0000ffffffffffff, 0x0800, pkth3_ipv4, pkth3_size);  
  //  wait_cycle(CPU_FREQ);
  }
  uart_send_array(UART0, "ETH off:\n", 9);
*/

  uint8_t error;
  uint64_t cycle = read_cycle();
  dbg_uart_msg(UART0, "RDCYCLE done", 12);

  // ******************************
  //        SENSORS / ETHERNET
  // ******************************
  dbg_uart_msg(UART0, "SENSOR CFG", 10);
  uint8_t measure[12];
  //tcn75a_init(I2C0, 0x7);
  adt7420_init(I2C0, 0x3);
  hdc1080_init(I2C0);
  dbg_uart_msg(UART0, "CFG DONE", 8);

  // ******************************
  //             RTC
  // ******************************
  dbg_uart_msg(UART0, "RTC CFG", 7);
  uint8_t time_init[12];
  time_init[0] = 0x80;
  uint8_t time_now[12];
  time_struct time_format;
  mcp79410_init(I2C0, MCP79410_RTCC_I2C_ADDR);
  error = mcp79410_write_time_sec(I2C0, (time_init + 0));
  if (error) {
    dbg_uart_msg(UART0, "ERROR CFG", 9);
  }
  dbg_uart_msg(UART0, "CFG DONE", 8);

  dbg_uart_msg(UART0, "RTC SRAM", 8);
  uint8_t sram_buf[64];
  error = mcp79410_read_sram(I2C0, 0x00, sram_buf, 64);
  dbg_uart_mem_hex(UART0, sram_buf, 64);
  if (error) {
    dbg_uart_msg(UART0, "ERROR0 SRAM", 11);
  }
  uint8_t sram_wdata[4] = {0x18, 0x10, 0x95, 0x51};
  error = mcp79410_write_sram(I2C0, 0x00, (sram_wdata + 0), 2);
  if (error) {
    dbg_uart_msg(UART0, "ERROR1 SRAM", 11);
  }
  error = mcp79410_write_sram(I2C0, 0x10, (sram_wdata + 2), 2);
  if (error) {
    dbg_uart_msg(UART0, "ERROR2 SRAM", 11);
  }
  error = mcp79410_write_sram(I2C0, 0x24, (sram_wdata + 0), 4);
  if (error) {
    dbg_uart_msg(UART0, "ERROR3 SRAM", 11);
  }
  error = mcp79410_read_sram(I2C0, 0x00, sram_buf, 64);
  dbg_uart_mem_hex(UART0, sram_buf, 64);
  if (error) {
    dbg_uart_msg(UART0, "ERROR4 SRAM", 11);
  }
  dbg_uart_msg(UART0, "SRAM DONE", 9);
  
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

    if (read_cycle() > (cycle + 100000)) {
      cycle = read_cycle();

      // ******************************
      //        SENSORS / ETHERNET
      // ******************************
//      error = tcn75a_read_temperature(I2C0, 0x7, (measure + 0));
//      if (error) {
//        dbg_uart_msg(UART0, "ERROR TCN", 9);
//      }
//      dbg_uart_mem_hex(UART0, (measure + 0), 2);
//      dbg_uart_msg(UART0, "END TCN", 7);

      error = adt7420_read_temperature(I2C0, 0x3, (measure + 0));
      if (error) {
        dbg_uart_msg(UART0, "ERROR ADT", 9);
      }
      dbg_uart_mem_hex(UART0, (measure + 0), 2);
      dbg_uart_msg(UART0, "END ADT", 7);

//      error = hdc1080_read_temperature(I2C0, (measure + 2));
//      if (error) {
//        dbg_uart_msg(UART0, "ERROR TMP", 9);
//      }
//      dbg_uart_mem_hex(UART0, (measure + 2), 2);      
//      dbg_uart_msg(UART0, "FORMAT", 6);
//      uint16_t tmp_format = (((uint16_t) measure[2]) << 8) | ((uint16_t) measure[3]);
//      tmp_format = ((tmp_format * 165) >> 16) - 40;
//      dbg_uart_mem_hex(UART0, (uint8_t *) &tmp_format, 2);  
//      dbg_uart_msg(UART0, "END TMP", 7);

//      error = hdc1080_read_humidity(I2C0, (measure + 4));
//      if (error) {
//        dbg_uart_msg(UART0, "ERROR HUM", 9);
//      }
//      dbg_uart_mem_hex(UART0, (measure + 4), 2);
//      dbg_uart_msg(UART0, "FORMAT", 6);
//      uint16_t hum_format = (((uint16_t) measure[4]) << 8) | ((uint16_t) measure[5]);
//      hum_format = ((hum_format * 100) >> 16);
//      dbg_uart_mem_hex(UART0, (uint8_t *) &hum_format, 2);  
//      dbg_uart_msg(UART0, "END HUM", 7);

//      error = hdc1080_read_measure(I2C0, (measure + 6));
//      if (error) {
//        dbg_uart_msg(UART0, "ERROR MEA", 9);
//      }
//      dbg_uart_mem_hex(UART0, (measure + 6), 4);
//      dbg_uart_msg(UART0, "END MEA", 7);
//      
//      dbg_uart_msg(UART0, "Measurements:", 13);
//      dbg_uart_mem_hex(UART0, measure, 12);

      uint32_t pktt_size = 0;
      pktt_size = udp_ipv4_packet_format(pktt_udp, 0xc0a80040, 0xc0a80040, 1995, 1810, measure, 12);
      pktt_size = ipv4_packet_format(pktt_ipv4, 0x11, 0xc0a80040, 0xc0a80040, pktt_udp, pktt_size);
      eth_mac_tx_frame(ETH_MAC0, 1, 0x0000ffffffffffff, 0x0800, pktt_ipv4, pktt_size);
      dbg_uart_mem_hex(UART0, pktt_ipv4, pktt_size);

      // ******************************
      //             RTC
      // ******************************
//      error = mcp79410_read_time_reg(I2C0, (time_now + 0));
//      if (error) {
//        dbg_uart_msg(UART0, "ERROR SEC", 9);
//      }
//      dbg_uart_mem_hex(UART0, (time_now + 0), 10);
//      dbg_uart_msg(UART0, "END SEC", 7);
//
//      error = mcp79410_read_time_format(I2C0, &time_format, 21);
//      if (error) {
//        dbg_uart_msg(UART0, "ERROR TFORMAT", 13);
//      }
//      dbg_uart_mem_hex(UART0, (uint8_t *) &time_format, 8);
//      dbg_uart_msg(UART0, "END TFORMAT", 11);      
    }
    
    while(!uart_status_idle(UART0));
  }

  //wait_cycle(5000);
}