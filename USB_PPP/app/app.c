#include "app.h"
#include "usb_ppp_host.h"
#include "modem_at.h"
#include "ppp_service.h"
#include "mqtt_service.h"
#include "logger.h"
#include <string.h>
#include "usart.h"

#define TAG "APP"

static osThreadId_t app_task_handle;
static bool         mqtt_started = false;

static const osThreadAttr_t app_task_attr = {
    .name       = "app_task",
    .stack_size = APP_TASK_STACK_SIZE * 4,
    .priority   = APP_TASK_PRIORITY
};

static void uart_log_write(const char *s) {
    HAL_UART_Transmit(&huart3, (uint8_t *)s, strlen(s), 5);
}

static void on_mqtt_incoming(const char *topic, const uint8_t *payload, uint16_t len) {
    char buf[128] = {0};
    uint16_t copy_len = len < sizeof(buf) - 1 ? len : sizeof(buf) - 1;
    memcpy(buf, payload, copy_len);
    buf[copy_len] = 0;
    log_info(TAG, "MQTT RX topic=%s data=%s len=%d", topic, buf, len);
}

// static void on_ppp_ready(void) {
//     usb_ppp_host_set_ppp_mode(true);
//     ppp_service_init();
//     osThreadFlagsSet(app_task_handle, 0x01);
// }

static void on_ppp_ready(void) {
    usb_ppp_host_set_ppp_mode(true);
    osThreadFlagsSet(app_task_handle, 0x01); 
}

void usb_ppp_notify_disconnect(void) {
    log_warn(TAG, "USB disconnected, resetting state");
    ppp_service_stop();
    mqtt_started = false;
    osThreadFlagsSet(app_task_handle, 0x02);
}

void app_init(void) {
    logger_init(LOGGER_DEBUG, uart_log_write);
    log_info(TAG, "app init");
    usb_ppp_host_init();
    modem_at_init();
    modem_at_register_ppp_ready_cb(on_ppp_ready);
    app_task_handle = osThreadNew(app_task, NULL, &app_task_attr);
}

void app_task(void *arg) {
    (void)arg;
    log_info(TAG, "task started, waiting for PPP");

    for (;;) {
        uint32_t flags = osThreadFlagsWait(0x03, osFlagsWaitAny, osWaitForever);

        if (flags & 0x02) {
            log_warn(TAG, "USB disconnect event, waiting for reconnect");
            mqtt_service_stop();
            mqtt_started = false;
            continue;
        }

        if (flags & 0x01) {
            log_info(TAG, "PPP connected, init PPP service");
            ppp_service_init(); 

            log_info(TAG, "waiting for IP");
            while (!ppp_service_is_connected()) {
                osDelay(100);
            }

            log_info(TAG, "IP ready, starting MQTT");
            if (!mqtt_started) {
                mqtt_service_register_incoming_cb(on_mqtt_incoming);
                mqtt_service_init();
                mqtt_started = true;
            }

            while (!mqtt_service_is_connected()) {
                osDelay(100);
            }

            const char *msg = "hello from STM32H563";
            bool ok = mqtt_service_publish(MQTT_TOPIC_PUB, msg, strlen(msg), 0, 0);
            log_info(TAG, "publish result: %s", ok ? "OK" : "FAIL");
        }
    }
}

void USB_DRD_FS_IRQHandler(void) {
    tuh_int_handler(0, true);
}