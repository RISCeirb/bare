/*
 * File: main.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-08-22 11:35:08 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "main.h"

uint8_t pkt_test[512] = {
  'x', 'A', 'x', 'B', 'x', 'C', 'x', 'D', 'x', 'E', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'Y', 'x', 'x',
  'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x'
};


void main() {  
  uart_config(UART_MAIN, UART_ON, UART_D8, UART_PARITY_YES, UART_STOP_ONE, UART_IRQ_RX_NO, UART_IRQ_TX_NO, UART_BAUD_230400);  
  uart_tx_array(UART_MAIN, "\nStart bare-metal software ...\n", 31);
  __uart_tx_wait_idle(UART_MAIN); 

#if (BOARD_D32_N > 0)
  D32_0->DOUT = 0x55;
#endif

#if (BOARD_I2C_N > 0)
  uint8_t adt7420_id[1];
  uint8_t adt7420_tmp[2];

  adt7420_id[0] = 0xff;

  adt7420_init(I2C0, 0b11);
  adt7420_read_id(I2C0, 0b11, adt7420_id);
  dbg_uart_string(UART_MAIN, "ADT ID:", false);
  dbg_uart_dump_hex(UART_MAIN, adt7420_id, 1, false);

  __i2c_idle(I2C0);
  wait_cycle(1000);

  adt7420_read_temperature(I2C0, 0b11, adt7420_tmp);
  dbg_uart_string(UART_MAIN, "ADT TMP:", false);
  dbg_uart_dump_hex(UART_MAIN, adt7420_tmp, 2, false);
#endif

#if (BOARD_SCAN7S_N > 0)
  scan7s_config(SCAN7S0, 0xff, 0, 0, 1, 2000);
  __scan7s_write_c0_3_u32(SCAN7S0, 0x00000000);
  __scan7s_write_c4_7_u32(SCAN7S0, 0x00000000);
#endif


  dbg_uart_string(UART_MAIN, "Ethernet MAC 0: Initialize ...", false);
#if (BOARD_ETH_MAC_N > 0)
//  eth_mac_init(ETH_MAC0, true, ETH_MAC_FORMAT_RMII, ETH_MAC_SPEED_M100, MAC_ADDR, 24);
  eth_mac_init(ETH_MAC0, false, ETH_MAC_FORMAT_RMII, ETH_MAC_SPEED_M100, MAC_ADDR, 24);
  eth_mac_rx_init(ETH_MAC0, true, false, true, false, false, true);
  eth_mac_tx_init(ETH_MAC0, true, false, 0x00);
#endif
  dbg_uart_string(UART_MAIN, "Ethernet MAC 0: Done.", false);

#if (BOARD_LED_N >= 2)
  gpio_pin_set(GPIO_LED0, GPIO_PIN_LED0);
  gpio_pin_rst(GPIO_LED1, GPIO_PIN_LED1);
#endif
#if (BOARD_LED_N >= 4)
  gpio_pin_rst(GPIO_LED2, GPIO_PIN_LED2);
  gpio_pin_rst(GPIO_LED3, GPIO_PIN_LED3);
#endif
#if (BOARD_LED_N >= 8 )
  gpio_pin_rst(GPIO_LED4, GPIO_PIN_LED4);
  gpio_pin_rst(GPIO_LED5, GPIO_PIN_LED5);
  gpio_pin_rst(GPIO_LED6, GPIO_PIN_LED6);
  gpio_pin_rst(GPIO_LED7, GPIO_PIN_LED7);
#endif

  uint8_t btn0_state = 0;
  uint8_t btn1_state = 0;

  volatile uint32_t* MIG_0 = (volatile uint32_t*) 0x80000000;
//  volatile uint16_t VGA_1080P[1920][1080];
//  VGA_1080P = (volatile uint16_t*) 0x80000000;
//  volatile uint32_t* DISPLAY_0 = (volatile uint32_t*) 0x1e000000;
#if (BOARD_DISPLAY_N > 0)
  DISPLAY0->ADDR = 0x80000000;
  DISPLAY0->OFFSET = 0x003f4800;
  DISPLAY0->CONFIG = 0x0000303;  // Enabled, Aligned, Resolution 3 (1080p)
#endif

//  for (uint32_t tmp = 0; tmp < 100000; tmp = tmp + 1) {
//    MIG_0[tmp] = 0x0f00000f;
//  }
//  for (uint32_t tmp = 100000; tmp < 200000; tmp = tmp + 1) {
//    MIG_0[tmp] = 0x00f000f0;
//  }
//
//  for (uint32_t tmp = 350000; tmp < 351000; tmp = tmp + 1) {
//    MIG_0[tmp] = 0x06780678;
//  }
//  for (uint32_t tmp = 351000; tmp < 352000; tmp = tmp + 1) {
//    MIG_0[tmp] = 0x00000000;
//  }
//  for (uint32_t tmp = 352000; tmp < 353000; tmp = tmp + 1) {
//    MIG_0[tmp] = 0x019e019e;
//  }
//
//  for (uint32_t tmp = 500000; tmp < 600000; tmp = tmp + 1) {
//    MIG_0[tmp] = 0x06780678;
//  }
//  for (uint32_t tmp = 700000; tmp < 800000; tmp = tmp + 1) {
//    MIG_0[tmp] = 0x01230123;
//  }

  uint32_t px1 = 0;
  uint32_t px2 = 0;
  uint32_t px3 = 0;
  uint32_t px4 = 0;
  uint32_t px_step1 = 0;
  uint32_t px_step2 = 0;
  uint32_t px_step3 = 0;
  uint32_t px_step4 = 0;

  FRAME_1080p.buffer = (volatile uint16_t*) 0x80000000;
  FRAME_1080p.wptr = 1036800;

  while (1) {
//    dbg_uart_string(UART_MAIN, "Start loop.", false);
    // MIG EXAMPLE: Start

//    MIG_0[0] = 0x1;
//    MIG_0[1] = 0x2;
//    MIG_0[18] = 0x12345678;
//    MIG_0[28] = 0x12345678;
//    MIG_0[18] = 0xaabbccdd;
//    volatile uint32_t mig_read = MIG_0[6];
//
//#if (BOARD_LED_N > 6)
//    if (MIG_0[1] == 0x2) {
//      gpio_pin_set(GPIO_LED3, GPIO_PIN_LED3);
//    }  
//    if (MIG_0[0] != 0x1) {
//      gpio_pin_set(GPIO_LED4, GPIO_PIN_LED4);
//    }   
//    if (MIG_0[18] == 0xaabbccdd) {
//      gpio_pin_set(GPIO_LED5, GPIO_PIN_LED5);
//    }    
//    if (MIG_0[18] != 0x12345678) {
//      gpio_pin_set(GPIO_LED6, GPIO_PIN_LED6);
//    }          
//#endif

    // MIG EXAMPLE: End

    // DISPLAY EXAMPLE: Start
//  480p
//    DISPLAY_0[4] = 0x80000000;
//    DISPLAY_0[6] = 0x00096000;
//    DISPLAY_0[12] = 0x0004b000;
//    DISPLAY_0[0] = 0x0000003;
//  1080p
//    DISPLAY_0[4] = 0x80000000;
//    DISPLAY_0[6] = 0x003f4800;
//    DISPLAY_0[12] = 0x001fa400;
//    DISPLAY_0[0] = 0x0000303;


    // DISPLAY EXAMPLE: End
  
#if (BOARD_BTN_N >= 2)
    if (gpio_pin_read_in(GPIO_BTN0, GPIO_PIN_BTN0)) {
      gpio_pin_rst(GPIO_LED1, GPIO_PIN_LED1);

      if (!btn0_state) {
        gpio_pin_inv(GPIO_LED0, GPIO_PIN_LED0);
        uart_tx_array(UART_MAIN, "BTN0 pushed !\n", 14);
      }

      btn0_state = 1;
      btn1_state = 0;
    } else if (gpio_pin_read_in(GPIO_BTN1, GPIO_PIN_BTN1)) {
      gpio_pin_rst(GPIO_LED0, GPIO_PIN_LED0);

      if (!btn1_state) {
        gpio_pin_inv(GPIO_LED1, GPIO_PIN_LED1);
        uart_tx_array(UART_MAIN, "BTN1 pushed !\n", 14);
      }

      btn0_state = 0;
      btn1_state = 1;
    } else {
      btn0_state = 0;
      btn1_state = 0;
    }
#endif
//#if (BOARD_ETH_MAC_N > 0)
//    eth_mac_tx_buf_write_frame(ETH_MAC0, 0, 0, MAC_BROAD, ETHERTYPE_IPV4, pkt_test, 8);
//    wait_cycle(CPU_FREQ * 5);
//#endif

#if (BOARD_BTN_N >= 2)
    if ((px1 >= 0x00100000) || gpio_pin_read_in(GPIO_BTN2, GPIO_PIN_BTN2)) {
      uint32_t offset = 0;
      while ((offset < 0x00100000) && ((px1 >= 0x00100000) || gpio_pin_read_in(GPIO_BTN2, GPIO_PIN_BTN2))) {
        gpio_pin_set(GPIO_LED2, GPIO_PIN_LED2);
        MIG_0[offset] = 0x08050805;
        offset = offset + 1;
        wait_cycle(50);
      }

      px1 = 0;
      px2 = 0;
      px3 = 0;
      px4 = 0;
      px_step1 = 0;
      px_step2 = 0;
      px_step3 = 0;
      px_step4 = 0;
    } else if (gpio_pin_read_in(GPIO_BTN3, GPIO_PIN_BTN3)) {
      for (uint32_t offset = 0; offset < 0x00080000; offset = offset + 1) {
        MIG_0[offset] = 0x0fff0fff;
      }
      
      px1 = 0;
      px2 = 0;
      px3 = 0;
      px4 = 0;
      px_step1 = 0;
      px_step2 = 0;
      px_step3 = 0;
      px_step4 = 0;

      wait_cycle(10000);
    } else {
      if (px1 >= px_step1) {
        MIG_0[px1] = 0x0f900f90;        
        px_step1 = px1 + 4;
      }

      if (px1 >= px_step2) {
        MIG_0[px2] = 0x060c060c;        
        px_step2 = px1 + 4;
        px2 = px2 + 1;
      }

      if (px1 >= px_step3) {
        MIG_0[px3] = 0x00af00af;        
        px_step3 = px1 + 9;
        px3 = px3 + 1;
      }

      if (px1 >= px_step4) {
        MIG_0[px4] = 0x06900690;        
        px_step4 = px1 + 2;
        px4 = px4 + 1;
      }
      
      px1 = px1 + 1;
    }
#endif

#if (BOARD_BTN_N >= 5)
  gpio_pin_set(GPIOC, 18);
  if (gpio_pin_read_in(GPIO_BTN4, GPIO_PIN_BTN4)) {
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_PLAIN, 0xffff, 0x0000, false);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['a'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII[97], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['r'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['a'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII[':'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII[97], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['!'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['O'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['U'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['l'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['m'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['n'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['o'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['p'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);
//    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['q'], 0x0000, 0x0fff, true);
//    FONT16_separator(&FRAME_1080p, 0x0000, true);

    for (uint8_t c = 32; c < 127; c = c + 1) {
      FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII[c], 0x0000, 0x0fff, true);
      FONT16_separator(&FRAME_1080p, 0x0000, true);

      if ((FRAME_1080p.length - (FRAME_1080p.wptr % FRAME_1080p.length)) < 9) {
        if (((FRAME_1080p.wptr / FRAME_1080p.length) + 16) >= FRAME_1080p.height) {
          FRAME_1080p.wptr = 0;
        } else {
          FRAME_1080p.wptr = ((FRAME_1080p.wptr / FRAME_1080p.length) + 16) * FRAME_1080p.length;
        }        
      }
    }

    const char str_display[] = "OUAIRIDIOT AU BOULOT NOW!";
    uint8_t c_str = 0;

    while (str_display[c_str] != '\0') {
      FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII[str_display[c_str]], 0x0000, 0x00f0, true);
      FONT16_separator(&FRAME_1080p, 0x0000, true);
      
//      char str_val[30];

//      sprintf(str_val, "wptr: %d.", FRAME_1080p.wptr);
//      dbg_uart_string(UART_MAIN, str_val, false);

      if ((FRAME_1080p.length - (FRAME_1080p.wptr % FRAME_1080p.length)) < 9) {
//        dbg_uart_string(UART_MAIN, "end line !", false);
        if (((FRAME_1080p.wptr / FRAME_1080p.length) + 16) >= FRAME_1080p.height) {
          FRAME_1080p.wptr = 0;
        } else {
          FRAME_1080p.wptr = ((FRAME_1080p.wptr / FRAME_1080p.length) + 16) * FRAME_1080p.length;
        }        
      }

//      sprintf(str_val, "wptr: %d.", FRAME_1080p.wptr);
//      dbg_uart_string(UART_MAIN, str_val, false);

      c_str = c_str + 1;
    }

    uint32_t save_wptr = FRAME_1080p.wptr;

    FRAME_1080p.wptr = 1920 * 16 * 10;
    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['L'], 0x0000, 0x0fff, true);

    FRAME_1080p.wptr = 1920 * 16 * 11;
    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['O'], 0x0000, 0x0fff, true);

    FRAME_1080p.wptr = 1920 * 16 * 10 + 1908;
    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['*'], 0x0000, 0x0fff, true);

    FRAME_1080p.wptr = 1920 * 16 * 11 + 1908;
    FONT16_display(&FRAME_1080p, (uint8_t *) FONT16_ASCII['*'], 0x0000, 0x0fff, true);

    FRAME_1080p.wptr = save_wptr;
  }  
  gpio_pin_rst(GPIOC, 18);
#endif

#if (BOARD_SW_N >= 4)
  if (gpio_pin_read_in(GPIO_SW3, GPIO_PIN_SW3)) {
    DISPLAY0->ADDR = 0x80000000;
    DISPLAY0->OFFSET = 0x003f4800;
    DISPLAY0->CONFIG = 0x0000303;  // Resolution 3 (1080p), Aligned, Enabled
  }
  if (gpio_pin_read_in(GPIO_SW0, GPIO_PIN_SW0)) {
    DISPLAY0->ADDR = 0x80000000;
    DISPLAY0->OFFSET = 0x00096000;
    DISPLAY0->CONFIG = 0x0000003;  // Resolution 0 (480p), Aligned, Enabled
  }
#endif
    wait_cycle(20000);
  }
}
