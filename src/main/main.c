/*
 * File: main.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-06-13 12:07:52 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "main.h"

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
