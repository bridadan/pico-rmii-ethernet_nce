/*
 * Copyright (c) 2024 Rob Scott, portions copyrighted as below:
 *
 * Copyright (c) 2021 Sandeep Mistry
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "pico/multicore.h"
#include "pico/stdlib.h"

#include "lwip/dhcp.h"
#include "lwip/init.h"

#include "iperf.h"
#include "rmii_ethernet/netif.h"

extern err_t netif_rmii_ethernet_low_init(struct netif *netif);
extern err_t netif_rmii_ethernet_output(struct netif *netif, struct pbuf *p);

void netif_link_callback(struct netif *netif) {
  printf("netif link status changed %s\n",
         netif_is_link_up(netif) ? "up" : "down");
}

void netif_status_callback(struct netif *netif) {
  printf("netif status changed %s\n", ip4addr_ntoa(netif_ip4_addr(netif)));
}

int main() {
  // LWIP network interface
  struct netif netif;

  // Do board specific init
  arch_pico_init();

  printf("&&& pico rmii ethernet - iperf\n");

  // Initialize the PIO-based RMII Ethernet network interface
  if (netif_rmii_ethernet_low_init(NULL) != ERR_OK) {
    printf("Failed to open ethernet interface\n");
    return -1;
  }
  printf("Ethernet interface initialized\n");

  // TODO construct the pbuf
  const size_t len = 200;
  uint8_t payload[210];
  struct pbuf my_pbuf;
  struct pbuf* p = &my_pbuf;


  p->payload = payload;
  p->next = NULL;
  p->len = p->tot_len = len;
  /*
  for (size_t i = 0; i < len; i++) {
    ((uint8_t*) p->payload)[i] = i % 256;
  }
  */

  if (netif_rmii_ethernet_output(NULL, p) != ERR_OK) {
    printf("Failed to output1\n");
    return -1;
  }

  if (netif_rmii_ethernet_output(NULL, p) != ERR_OK) {
    printf("Failed to output2\n");
    return -1;
  }

  while (1) {
    tight_loop_contents();
  }

  return 0;
}
