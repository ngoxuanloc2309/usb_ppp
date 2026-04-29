#ifndef USB_PPP_HOST_H
#define USB_PPP_HOST_H

#include <stdint.h>
#include <stdbool.h>
#include "app_config.h"
#include "tusb.h"
#include "tusb_config.h"

void usb_ppp_host_init(void);
bool usb_ppp_host_cdc_mounted(void);
uint8_t usb_ppp_host_cdc_idx(void);
void usb_ppp_notify_disconnect(void);
void usb_ppp_host_set_ppp_mode(bool enable);

#endif