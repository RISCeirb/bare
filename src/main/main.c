/*
 * File: main.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-05-23 02:46:05 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "main.h"

uint8_t pkt_ntp[128];
uint8_t pkt_udp[256];
uint8_t pkt_ipv4[256];

uint32_t ntp_packet_format(uint8_t* packet, uint8_t li, uint8_t vn, uint8_t mode, uint8_t stratum, uint8_t poll, uint8_t precision, uint32_t root_delay, uint32_t root_disp, uint32_t ref_id, uint64_t ref_time, uint64_t ori_time, uint64_t rec_time, uint64_t tr_time, uint8_t use_auth, uint32_t key, uint8_t *msg) {
  // Process packet length
  uint16_t plen = 48;

  if (use_auth) {
    plen = plen + 20;
  }

  // Process/store LI VN MODE
  packet[0] = (uint8_t) (((li & 0b11) << 6) | ((vn & 0b111) << 3) | (mode & 0b111));

  // Process/store stratum
  packet[1] = (uint8_t) stratum;

  // Process/store poll
  packet[2] = (uint8_t) poll;

  // Process/store precision
  packet[3] = (uint8_t) precision;

  // Process/store root delay
  packet[4] = (uint8_t) (root_delay);
  packet[5] = (uint8_t) (root_delay >> 8);
  packet[6] = (uint8_t) (root_delay >> 16);
  packet[7] = (uint8_t) (root_delay >> 24);

  // Process/store root dispersion
  packet[8] = (uint8_t) (root_disp);
  packet[9] = (uint8_t) (root_disp >> 8);
  packet[10] = (uint8_t) (root_disp >> 16);
  packet[11] = (uint8_t) (root_disp >> 24);

  // Process/store reference identifier
  packet[12] = (uint8_t) (ref_id);
  packet[13] = (uint8_t) (ref_id >> 8);
  packet[14] = (uint8_t) (ref_id >> 16);
  packet[15] = (uint8_t) (ref_id >> 24);

  // Process/store reference timestamp
  packet[16] = (uint8_t) (ref_time);
  packet[17] = (uint8_t) (ref_time >> 8);
  packet[18] = (uint8_t) (ref_time >> 16);
  packet[19] = (uint8_t) (ref_time >> 24);
  packet[20] = (uint8_t) (ref_time >> 32);
  packet[21] = (uint8_t) (ref_time >> 40);
  packet[22] = (uint8_t) (ref_time >> 48);
  packet[23] = (uint8_t) (ref_time >> 56);

  // Process/store originate timestamp
  packet[24] = (uint8_t) (ori_time);
  packet[25] = (uint8_t) (ori_time >> 8);
  packet[26] = (uint8_t) (ori_time >> 16);
  packet[27] = (uint8_t) (ori_time >> 24);
  packet[28] = (uint8_t) (ori_time >> 32);
  packet[29] = (uint8_t) (ori_time >> 40);
  packet[30] = (uint8_t) (ori_time >> 48);
  packet[31] = (uint8_t) (ori_time >> 56);

  // Process/store receive timestamp
  packet[32] = (uint8_t) (rec_time);
  packet[33] = (uint8_t) (rec_time >> 8);
  packet[34] = (uint8_t) (rec_time >> 16);
  packet[35] = (uint8_t) (rec_time >> 24);
  packet[36] = (uint8_t) (rec_time >> 32);
  packet[37] = (uint8_t) (rec_time >> 40);
  packet[38] = (uint8_t) (rec_time >> 48);
  packet[39] = (uint8_t) (rec_time >> 56);

  // Process/store transmit timestamp
  packet[40] = (uint8_t) (tr_time);
  packet[41] = (uint8_t) (tr_time >> 8);
  packet[42] = (uint8_t) (tr_time >> 16);
  packet[43] = (uint8_t) (tr_time >> 24);
  packet[44] = (uint8_t) (tr_time >> 32);
  packet[45] = (uint8_t) (tr_time >> 40);
  packet[46] = (uint8_t) (tr_time >> 48);
  packet[47] = (uint8_t) (tr_time >> 56);

  // Authentication (optional)
  if (use_auth) {
    // Process/store key identifier
    packet[48] = (uint8_t) (key);
    packet[49] = (uint8_t) (key >> 8);
    packet[50] = (uint8_t) (key >> 16);
    packet[51] = (uint8_t) (key >> 24);

    // Process/store message digest
    for (uint8_t b = 0; b < 16; b = b + 1) {
      packet[52 + b] = msg[b];
    }
  }

  return plen;
}

//uint8_t pkt_test[16] = {
//  0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
//  0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
//};

//uint8_t pkt_test[512] = {
//  'O', 'U', 'A', 'I', 'R', 'I', 'D', 'I', 'O', 'T', ' ', 'A', 'U', ' ', 'B', 'O', 'U', 'L', 'O', 'T', '!', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ',
//  'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x'
//};

uint8_t pkt_test[512] = {
  'x', 'A', 'x', 'B', 'x', 'C', 'x', 'D', 'x', 'E', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'Y', 'x', 'x',
  'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x'
};

void main() {  
  uart_config(UART0, 1, 1, 1, 1, 0, UART_BAUD_230400);
  
  uart_send_array(UART0, "\nStart bare-metal software ...\n", 31);
  uart_send_array(UART0, "[OK] Initialization.\n", 21);

  while(!uart_status_idle(UART0));

#if defined(BOARD_GENESYS_2)
  eth_mac_init(ETH_MAC0, false, FORMAT_RGMII, SPEED_M1000, MAC_GENESYS_2, 12); 
#elif defined(BOARD_SIM)
  eth_mac_init(ETH_MAC0, true, FORMAT_RMII, SPEED_M100, MAC_GENESYS_2, 12); 
#else 
  eth_mac_init(ETH_MAC0, false, FORMAT_RMII, SPEED_M100, MAC_NEXYS_A7_100T, 24);
#endif

  eth_mac_tx_init(ETH_MAC0, true, false, 0x00);
  eth_mac_rx_init(ETH_MAC0, true, false, true, false, false, true);

  bool rx_buf_av;
  uint8_t rx_buf_slct;
  uint8_t rx_frame[256];
  uint32_t rx_frame_size;
  uint8_t rx_data[256];
  uint32_t rx_data_size;
  uint64_t rx_mac_dst;
  uint64_t rx_mac_src;
  uint16_t rx_ethertype;
  uint64_t rx_state;
  ETH_PACKET_struct rx_packet;
  uint8_t rx_payload[256];
  rx_packet.PAYLOAD = rx_payload;

  while(1) {
    uint32_t pkt_size = 0;

    pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_test, 21);
    eth_mac_tx_buf_write_frame(ETH_MAC0, 0, 0, MAC_BROAD, ETHERTYPE_IPV4, pkt_ipv4, pkt_size);

    dbg_uart_msg(UART0, "RX LOOP:", 8);
    for (uint8_t rb = 0; rb < 4; rb = rb + 1) {
      if (__eth_mac_rx_status_buf_av(ETH_MAC0)) {
//        rx_buf_slct = eth_mac_rx_buf_slct(ETH_MAC0);
        rx_buf_slct = ETH_MAC0->RX_BUF_RSLCT;
        rx_state = (((uint64_t) ETH_MAC0->RX_BUF_STATE[1] << 32) | (uint64_t) ETH_MAC0->RX_BUF_STATE[0]);
        rx_frame_size = eth_mac_rx_buf_frame(ETH_MAC0, rx_buf_slct, rx_frame, 256);
        eth_frame_mac_dst(rx_frame, rx_frame_size, &rx_mac_dst);
        eth_frame_mac_src(rx_frame, rx_frame_size, &rx_mac_src);
        eth_frame_ethertype(rx_frame, rx_frame_size, &rx_ethertype);
        rx_data_size = eth_frame_data(rx_frame, rx_frame_size, rx_data);
   
        dbg_uart_msg(UART0, "--------------------", 20);
        dbg_uart_msg(UART0, "RECEIVED FRAME:", 15);
        dbg_uart_mem_hex(UART0, (uint8_t *) &rx_state, 8);
        dbg_uart_mem_hex(UART0, (uint8_t *) &rx_frame_size, 4);
        dbg_uart_mem_hex(UART0, (uint8_t *) &rx_mac_dst, 6);
        dbg_uart_mem_hex(UART0, (uint8_t *) &rx_mac_src, 6);
        dbg_uart_mem_hex(UART0, (uint8_t *) &rx_ethertype, 2);
        dbg_uart_mem_hex(UART0, (uint8_t *) rx_data, rx_data_size);
        switch (rx_ethertype) {
          case ETHERTYPE_IPV4:
            dbg_uart_msg(UART0, "IT's IPv4 !", 11);
            break;
          case ETHERTYPE_IPV6:
            dbg_uart_msg(UART0, "IT's IPv6 !", 11);
            break;
          case ETHERTYPE_ARP:
            dbg_uart_msg(UART0, "IT's ARP !", 10);
            break;
          default:
            dbg_uart_msg(UART0, "Unknown Ethertype !", 19);
            break;
        }
        dbg_uart_mem_hex(UART0, rx_frame, rx_frame_size);

        dbg_uart_msg(UART0, "RECEIVED PACKET:", 16);
        eth_frame_to_packet(rx_frame, rx_frame_size, &rx_packet);
        dbg_uart_mem_hex(UART0, (uint8_t *) &rx_packet.MAC_DST, 6);
        dbg_uart_mem_hex(UART0, (uint8_t *) &rx_packet.MAC_SRC, 6);
        dbg_uart_mem_hex(UART0, (uint8_t *) &rx_packet.ETHERTYPE, 2);
        dbg_uart_mem_hex(UART0, (uint8_t *) rx_packet.PAYLOAD, rx_packet.SIZE);
        dbg_uart_msg(UART0, "--------------------", 20);
      }
    }

//     eth_mac_rx_filter(ETH_MAC0, true, false, false, true);
// #if defined(BOARD_GENESYS_2) || defined(BOARD_NEXYS_A7_100T)
//     ETH_MAC0->CONFIG |= (1 << CONFIG_LOOP);
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_test, 32);
//     eth_mac_tx_buf_write_frame(ETH_MAC0, 0, 0, MAC_BROAD, ETHERTYPE_IPV4, pkt_ipv4, pkt_size);
// 
//     dbg_uart_msg(UART0, "RX LOOP:", 8);
// //    dbg_uart_msg(UART0, "RX DUMP:", 8);
//     while (eth_mac_rx_buf_slct(ETH_MAC0, &rx_buf_slct)) {
//       rx_state = (uint64_t) ((ETH_MAC0->RX_BUF_STATE[1] << 32) | ETH_MAC0->RX_BUF_STATE[0]);
//       rx_frame_size = eth_mac_rx_buf_frame(ETH_MAC0, rx_buf_slct, rx_frame, 256);
//       eth_frame_mac_dst(rx_frame, rx_frame_size, &rx_mac_dst);
//       eth_frame_src(rx_frame, rx_frame_size, &rx_mac_src);
// 
//       dbg_uart_msg(UART0, "RECEIVED PACKET:", 16);
//       dbg_uart_mem_hex(UART0, (uint8_t *) &rx_state, 8);
//       dbg_uart_mem_hex(UART0, (uint8_t *) &rx_frame_size, 4);
//       dbg_uart_mem_hex(UART0, (uint8_t *) &rx_mac_dst, 6);
//       dbg_uart_mem_hex(UART0, (uint8_t *) &rx_mac_src, 6);
//       dbg_uart_mem_hex(UART0, rx_frame, rx_frame_size);
//     }
//     ETH_MAC0->CONFIG &= ~(1 << CONFIG_LOOP);
// 
// #elif defined(BOARD_SIM)    
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_test, 21);
//     eth_mac_tx_buf_write_frame(ETH_MAC0, 1, 128, MAC_NEXYS_A7_100T, ETHERTYPE_IPV4, pkt_ipv4, pkt_size);
//     
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_test, 21);
//     eth_mac_tx_buf_write_frame(ETH_MAC0, 0, 0, MAC_GENESYS_2, ETHERTYPE_IPV4, pkt_ipv4, pkt_size);
// 
//     while (eth_mac_rx_buf_slct(ETH_MAC0, &rx_buf_slct)) {
//       SCRATCH->REG[0] ^= 1;
//       SCRATCH->REG[1] = rx_buf_slct;
//       rx_frame_size = eth_mac_rx_buf_frame(ETH_MAC0, rx_buf_slct, rx_frame, 256);
//       SCRATCH->REG[3] = rx_frame_size;
// 
//       eth_frame_mac_dst(rx_frame, rx_frame_size, &rx_mac_dst);
//       SCRATCH->REG[4] = rx_mac_dst;
//       SCRATCH->REG[5] = rx_mac_dst >> 32;
// 
//       eth_frame_src(rx_frame, rx_frame_size, &rx_mac_src);
//       SCRATCH->REG[6] = rx_mac_src;
//       SCRATCH->REG[7] = rx_mac_src >> 32;
// 
//       dbg_uart_msg(UART0, "RECEIVED PACKET:", 16);
//       dbg_uart_mem_hex(UART0, rx_frame, rx_frame_size);
// 
//       if (rx_mac_dst == MAC_GENESYS_2) {
//         gpio_pin_set(GPIO_LED, PIN_LED3);
//         gpio_pin_inv(GPIO_LED, PIN_LED4);
//       }
//     }
// 
//     // Sequence: filtered packets
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_test, 21);
//     eth_mac_tx_buf_write_frame(ETH_MAC0, 1, 128, MAC_NEXYS_A7_100T, ETHERTYPE_IPV4, pkt_ipv4, pkt_size);
//     
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_test, 21);
//     eth_mac_tx_buf_write_frame(ETH_MAC0, 1, 128, MAC_NEXYS_A7_100T, ETHERTYPE_IPV4, pkt_ipv4, pkt_size);
//     
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_test, 21);
//     eth_mac_tx_buf_write_frame(ETH_MAC0, 1, 128, MAC_BROAD, ETHERTYPE_IPV4, pkt_ipv4, pkt_size);
//     
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_test, 21);
//     eth_mac_tx_buf_write_frame(ETH_MAC0, 1, 128, MAC_NEXYS_A7_100T, ETHERTYPE_IPV4, pkt_ipv4, pkt_size);
//     
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_test, 21);
//     eth_mac_tx_buf_write_frame(ETH_MAC0, 1, 128, MAC_BROAD, ETHERTYPE_IPV4, pkt_ipv4, pkt_size);
//     
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_test, 21);
//     eth_mac_tx_buf_write_frame(ETH_MAC0, 1, 128, MAC_BROAD, ETHERTYPE_IPV4, pkt_ipv4, pkt_size);
// 
//     ETH_MAC0->RX_BUF_STATE[0] = 0;
//     
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_test, 200);
//     eth_mac_tx_buf_write_frame(ETH_MAC0, 1, 128, MAC_NEXYS_A7_100T, ETHERTYPE_IPV4, pkt_ipv4, pkt_size);
//     
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_test, 200);
//     eth_mac_tx_buf_write_frame(ETH_MAC0, 1, 128, MAC_NEXYS_A7_100T, ETHERTYPE_IPV4, pkt_ipv4, pkt_size);
// #endif

    gpio_pin_inv(GPIO_LED, PIN_LED0);
    wait_cycle(CPU_FREQ);
    gpio_pin_inv(GPIO_LED, PIN_LED1);
    gpio_pin_inv(GPIO_LED, PIN_LED3);
#if defined(BOARD_GENESYS_2)
    gpio_pin_inv(GPIO_LED, PIN_LED2);
    gpio_pin_inv(GPIO_LED, PIN_LED7);
#endif
  }
  
  

//  // Sensor config
//   uint8_t error;
//   uint8_t measure[12];
//   adt7420_init(I2C0, 0x3);
// 
//   // ETH config
//   eth_mac_init(ETH_MAC0, 0x000000183e046be8, ETH_FORMAT_DEFAULT);
// 
//   while(1) {    
//     error = adt7420_read_temperature(I2C0, 0x3, (measure + 0));
//     if (error) {
//       dbg_uart_msg(UART0, "ERROR ADT", 9);
//     }
//     dbg_uart_msg(UART0, "NEW TEMP ADT:", 13);
//     dbg_uart_mem_hex(UART0, (measure + 0), 2);
// 
//     uint32_t pkt_size = 0;
// 
//     // ETH: send temperature
//     pkt_size = udp_ipv4_packet_format(pkt_udp, IPV4_SRC, IPV4_SRC, 1995, 1810, measure, 2);
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_SRC, pkt_udp, pkt_size);
//     eth_mac_tx_frame(ETH_MAC0, 1, MAC_BROAD, 0x0800, pkt_ipv4, pkt_size);
// 
//     // ETH: NTP request
//     pkt_size = ntp_packet_format(pkt_ntp, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false, 0x00000000, NULL);
// //    dbg_uart_mem_hex(UART0, pkt_ntp, pkt_size);
//     pkt_size = udp_ipv4_packet_format(pkt_udp, IPV4_SRC, IPV4_DST, 123, 123, pkt_ntp, pkt_size);
// //    dbg_uart_mem_hex(UART0, pkt_udp, pkt_size);
//     pkt_size = ipv4_packet_format(pkt_ipv4, 0x11, IPV4_SRC, IPV4_DST, pkt_udp, pkt_size);
// //    dbg_uart_mem_hex(UART0, pkt_ipv4, pkt_size);
// 
//     eth_mac_tx_frame(ETH_MAC0, 1, MAC_BROAD, 0x0800, pkt_ipv4, pkt_size);
//     dbg_uart_msg(UART0, "END ETH", 7);
// 
// 
// 
//     wait_cycle(CPU_FREQ);
//   }
}
