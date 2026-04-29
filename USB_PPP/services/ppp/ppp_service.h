#ifndef PPP_SERVICE_H
#define PPP_SERVICE_H

#include <stdint.h>
#include <stdbool.h>
#include "app_config.h"

void ppp_service_init(void);
void ppp_service_input(const uint8_t *data, uint32_t len);
bool ppp_service_is_connected(void);
void ppp_service_stop(void);

#endif