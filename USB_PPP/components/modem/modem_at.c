#include "modem_at.h"
#include "modem_cmd_lists.h"
#include "usb_ppp_host.h"
#include "tusb.h"
#include "logger.h"
#include <string.h>
#include <stdio.h>

#define TAG "MODEM_AT"

static osThreadId_t       modem_task_handle;
static osMessageQueueId_t modem_rx_queue;
static modem_state_t      modem_state  = MODEM_STATE_IDLE;
static modem_ppp_ready_cb_t ppp_ready_cb = NULL;

static const osThreadAttr_t modem_task_attr = {
    .name       = "modem_at",
    .stack_size = MODEM_AT_TASK_STACK_SIZE * 4,
    .priority   = MODEM_AT_TASK_PRIORITY
};

typedef struct {
    uint8_t  data[MODEM_AT_BUF_SIZE];
    uint32_t len;
} modem_rx_msg_t;

static bool wait_response(const char *expected, uint32_t timeout_ms);
static void send_cmd(const char *cmd);
static void flush_rx_queue(void);

void modem_at_init(void) {
    log_info(TAG, "init");
    modem_rx_queue    = osMessageQueueNew(4, sizeof(modem_rx_msg_t), NULL);
    modem_task_handle = osThreadNew(modem_at_task, NULL, &modem_task_attr);
}

void modem_at_start(void) {
    log_info(TAG, "start sequence");
    modem_state = MODEM_STATE_INIT;
    osThreadState_t state = osThreadGetState(modem_task_handle);
    
    if (state == osThreadTerminated || state == osThreadInactive) {
        modem_task_handle = osThreadNew(modem_at_task, NULL, &modem_task_attr);
    } else if (state == osThreadBlocked || state == osThreadReady) {
        osThreadFlagsSet(modem_task_handle, 0x01);
    } else {
        osThreadResume(modem_task_handle);
        osDelay(10);
        osThreadFlagsSet(modem_task_handle, 0x01);
    }
}

modem_state_t modem_at_get_state(void) {
    return modem_state;
}

void modem_at_register_ppp_ready_cb(modem_ppp_ready_cb_t cb) {
    ppp_ready_cb = cb;
}

bool modem_at_send(const char *cmd) {
    if (!usb_ppp_host_cdc_mounted()) {
        log_warn(TAG, "CDC not mounted, skip TX");
        return false;
    }
    log_debug(TAG, "TX: %s", cmd);
    uint32_t len = strlen(cmd);
    tuh_cdc_write(usb_ppp_host_cdc_idx(), cmd, len);
    tuh_cdc_write_flush(usb_ppp_host_cdc_idx());
    return true;
}

void modem_at_on_rx(const uint8_t *data, uint32_t len) {
    modem_rx_msg_t msg;
    uint32_t copy_len = len < MODEM_AT_BUF_SIZE ? len : MODEM_AT_BUF_SIZE - 1;
    memcpy(msg.data, data, copy_len);
    msg.data[copy_len] = 0;
    msg.len = copy_len;
    osMessageQueuePut(modem_rx_queue, &msg, 0, 0);
}

static void send_cmd(const char *cmd) {
    modem_at_send(cmd);
}

static void flush_rx_queue(void) {
    modem_rx_msg_t msg;
    while (osMessageQueueGet(modem_rx_queue, &msg, NULL, 0) == osOK) {}
}

static bool wait_response(const char *expected, uint32_t timeout_ms) {
    modem_rx_msg_t msg;
    uint32_t elapsed = 0;
    uint32_t step    = 100;

    while (elapsed < timeout_ms) {
        if (osMessageQueueGet(modem_rx_queue, &msg, NULL, step) == osOK) {
            log_debug(TAG, "RX: %s", (char *)msg.data);
            if (strstr((char *)msg.data, expected)) {
                log_info(TAG, "got expected: %s", expected);
                return true;
            }
        }
        elapsed += step;
    }
    log_warn(TAG, "timeout waiting for: %s", expected);
    return false;
}

void modem_at_task(void *arg) {
    (void)arg;
    log_info(TAG, "task started, waiting for trigger");

    for (;;) {
        osThreadFlagsWait(0x01, osFlagsWaitAny, osWaitForever);
        osDelay(3636);

        flush_rx_queue();

        log_info(TAG, "AT sequence begin");

        modem_state = MODEM_STATE_INIT;
        send_cmd(MODEM_CMD_ATE0);
        if (!wait_response(MODEM_RESP_OK, MODEM_AT_TIMEOUT_MS)) {
            log_error(TAG, "ATE0 failed");
            modem_state = MODEM_STATE_ERROR;
            continue;
        }

        modem_state = MODEM_STATE_CHECK_SIM;
        send_cmd(MODEM_CMD_CPIN);
        if (!wait_response(MODEM_RESP_READY, MODEM_AT_TIMEOUT_MS)) {
            log_error(TAG, "SIM not ready");
            modem_state = MODEM_STATE_ERROR;
            continue;
        }

        modem_state = MODEM_STATE_CHECK_SIGNAL;
        send_cmd(MODEM_CMD_CSQ);
        if (!wait_response(MODEM_RESP_OK, MODEM_AT_TIMEOUT_MS)) {
            log_error(TAG, "CSQ failed");
            modem_state = MODEM_STATE_ERROR;
            continue;
        }

        modem_state = MODEM_STATE_ATTACH;
        send_cmd(MODEM_CMD_CGATT);
        if (!wait_response(MODEM_RESP_OK, MODEM_AT_TIMEOUT_MS)) {
            log_error(TAG, "CGATT failed");
            modem_state = MODEM_STATE_ERROR;
            continue;
        }

        modem_state = MODEM_STATE_SET_APN;
        char cgdcont_cmd[64];
        snprintf(cgdcont_cmd, sizeof(cgdcont_cmd), MODEM_CMD_CGDCONT, MODEM_APN);
        send_cmd(cgdcont_cmd);
        if (!wait_response(MODEM_RESP_OK, MODEM_AT_TIMEOUT_MS)) {
            log_error(TAG, "CGDCONT failed");
            modem_state = MODEM_STATE_ERROR;
            continue;
        }

        modem_state = MODEM_STATE_DIAL;
        send_cmd(MODEM_CMD_DIAL);
        if (!wait_response(MODEM_RESP_CONNECT, MODEM_AT_TIMEOUT_MS * 3)) {
            log_error(TAG, "dial failed, no CONNECT");
            modem_state = MODEM_STATE_ERROR;
            continue;
        }

        modem_state = MODEM_STATE_PPP_READY;
        log_info(TAG, "PPP ready");
        if (ppp_ready_cb) {
            ppp_ready_cb();
        }

        osThreadSuspend(NULL);
    }
}