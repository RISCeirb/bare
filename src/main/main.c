/*
 * File: main.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-06-16 04:47:54 pm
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
  uart_config(UART_MAIN, 1, 1, 1, 1, 0, UART_BAUD_230400);  
  uart_tx_array(UART_MAIN, "\nStart bare-metal software ...\n", 31);
  __uart_tx_wait_idle(UART_MAIN); 

  
  D32_0->DOUT = 0x55;

#if (SCAN7S_N > 0)
  scan7s_config(SCAN7S0, 0xff, 0, 0, 1, 2000);
  __scan7s_write_c0_3_u32(SCAN7S0, 0x00000000);
  __scan7s_write_c4_7_u32(SCAN7S0, 0x00000000);
#endif


  dbg_uart_string(UART_MAIN, "Ethernet MAC 0: Initialize ...", false);
//  eth_mac_init(ETH_MAC0, true, FORMAT_RMII, SPEED_M100, MAC_ADDR, 24);
  eth_mac_init(ETH_MAC0, false, FORMAT_RMII, SPEED_M100, MAC_ADDR, 24);
  eth_mac_rx_init(ETH_MAC0, true, false, true, false, false, true);
  eth_mac_tx_init(ETH_MAC0, true, false, 0x00);
  dbg_uart_string(UART_MAIN, "Ethernet MAC 0: Done.", false);

  gpio_pin_set(GPIO_LED0,   GPIO_PIN_LED0);
  gpio_pin_rst(GPIO_LED1,   GPIO_PIN_LED1);
#if (GPIO_LED_N >= 4)
  gpio_pin_rst(GPIO_LED2,   GPIO_PIN_LED2);
  gpio_pin_rst(GPIO_LED3,   GPIO_PIN_LED3);
#endif
#if (GPIO_LED_N >= 8 )
  gpio_pin_rst(GPIO_LED4,   GPIO_PIN_LED4);
  gpio_pin_rst(GPIO_LED5,   GPIO_PIN_LED5);
  gpio_pin_rst(GPIO_LED6,   GPIO_PIN_LED6);
  gpio_pin_rst(GPIO_LED7,   GPIO_PIN_LED7);
#endif

  uint8_t btn0_state = 0;
  uint8_t btn1_state = 0;

  while (1) {
    eth_mac_tx_buf_write_frame(ETH_MAC0, 0, 0, MAC_BROAD, ETHERTYPE_IPV4, pkt_test, 8);

#if (GPIO_NBTN >= 2)
    if (gpio_pin_read(GPIO_BTN0, GPIO_PIN_BTN0)) {
      btn1_state = 0;
      gpio_pin_rst(GPIO_LED1,   GPIO_PIN_LED1);

      if (!btn0_state) {
        gpio_pin_set(GPIO_LED0,   GPIO_PIN_LED0);
        uart_tx_array(UART_MAIN, "BTN0 pushed !\n", 14);
      }
      btn0_state = 1;
    } else {
      btn0_state = 0;
      gpio_pin_rst(GPIO_LED0,   GPIO_PIN_LED0);

      if (gpio_pin_read(GPIO_BTN1, GPIO_PIN_BTN1)) {
        if (!btn1_state) {
          gpio_pin_set(GPIO_LED1,   GPIO_PIN_LED1);
          uart_tx_array(UART_MAIN, "BTN1 pushed !\n", 14);
        }
        btn1_state = 1;
      } else {
        btn1_state = 0;
        gpio_pin_rst(GPIO_LED1,   GPIO_PIN_LED1);
      }
    }
#endif
  }
}
