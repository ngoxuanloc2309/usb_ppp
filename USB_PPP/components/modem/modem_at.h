#ifndef MODEM_AT_H
#define MODEM_AT_H

#include <stdint.h>
#include <stdbool.h>
#include "app_config.h"

typedef enum {
    MODEM_STATE_IDLE = 0,
    MODEM_STATE_INIT,
    MODEM_STATE_CHECK_SIM,
    MODEM_STATE_CHECK_SIGNAL,
    MODEM_STATE_ATTACH,
    MODEM_STATE_SET_APN,
    MODEM_STATE_DIAL,
    MODEM_STATE_CONNECTING,
    MODEM_STATE_PPP_READY,
    MODEM_STATE_ERROR
} modem_state_t;

typedef void (*modem_ppp_ready_cb_t)(void);

void modem_at_init(void);
void modem_at_start(void);
modem_state_t modem_at_get_state(void);
void modem_at_register_ppp_ready_cb(modem_ppp_ready_cb_t cb);
bool modem_at_send(const char *cmd);
void modem_at_task(void *arg);

#endif