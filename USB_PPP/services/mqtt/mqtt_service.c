#include "mqtt_service.h"
#include "ppp_service.h"
#include "lwip/apps/mqtt.h"
#include "lwip/dns.h"
#include "lwip/tcpip.h"
#include "logger.h"
#include <string.h>

#define TAG "MQTT_SERVICE"

static mqtt_client_t        *mqtt_client   = NULL;
static bool                  connected     = false;
static mqtt_incoming_cb_t    incoming_cb   = NULL;

static osThreadId_t mqtt_task_handle;
static const osThreadAttr_t mqtt_task_attr = {
    .name       = "mqtt_svc",
    .stack_size = MQTT_SERVICE_TASK_STACK * 4,
    .priority   = MQTT_SERVICE_TASK_PRIORITY
};

static void mqtt_connection_cb(mqtt_client_t *client, void *arg, mqtt_connection_status_t status) {
    (void)client;
    (void)arg;

    if (status == MQTT_CONNECT_ACCEPTED) {
        connected = true;
        log_info(TAG, "connected to broker");
        osThreadFlagsSet(mqtt_task_handle, 0x01);

        err_t err = mqtt_subscribe(mqtt_client, MQTT_TOPIC_SUB, 0, NULL, NULL);
        if (err != ERR_OK) {
            log_warn(TAG, "subscribe failed: %d", err);
        } else {
            log_info(TAG, "subscribed to %s", MQTT_TOPIC_SUB);
        }
    } else {
        connected = false;
        log_warn(TAG, "connection failed: %d", status);
        osThreadFlagsSet(mqtt_task_handle, 0x01);
    }
}

static void mqtt_incoming_publish_cb(void *arg, const char *topic, u32_t tot_len) {
    (void)arg;
    (void)tot_len;
    log_debug(TAG, "incoming topic: %s len=%lu", topic, tot_len);
}

static void mqtt_incoming_data_cb(void *arg, const u8_t *data, u16_t len, u8_t flags) {
    (void)arg;
    (void)flags;
    if (incoming_cb != NULL) {
        incoming_cb(MQTT_TOPIC_SUB, data, len);
    }
}

static void dns_resolve_cb(const char *name, const ip_addr_t *ipaddr, void *arg) {
    (void)name;
    (void)arg;

    if (ipaddr == NULL) {
        log_error(TAG, "DNS resolve failed");
        osThreadFlagsSet(mqtt_task_handle, 0x02);
        return;
    }

    log_info(TAG, "broker IP: %s", ipaddr_ntoa(ipaddr));

    if (mqtt_client == NULL) {
        log_error(TAG, "mqtt_client is NULL in dns_resolve_cb");
        osThreadFlagsSet(mqtt_task_handle, 0x02);
        return;
    }

    struct mqtt_connect_client_info_t ci = {
        .client_id   = MQTT_CLIENT_ID,
        .client_user = NULL,
        .client_pass = NULL,
        .keep_alive  = MQTT_KEEPALIVE_SEC,
        .will_topic  = NULL,
        .will_msg    = NULL,
        .will_qos    = 0,
        .will_retain = 0
    };

    err_t err = mqtt_client_connect(mqtt_client, ipaddr, MQTT_BROKER_PORT,
                                    mqtt_connection_cb, NULL, &ci);
    if (err != ERR_OK) {
        log_error(TAG, "mqtt_client_connect failed: %d", err);
        osThreadFlagsSet(mqtt_task_handle, 0x02);
    }
}

static void mqtt_cleanup(void) {
    if (mqtt_client != NULL) {
        mqtt_client_free(mqtt_client);
        mqtt_client = NULL;
    }
    connected = false;
}

static void mqtt_service_task(void *arg) {
    (void)arg;
    log_info(TAG, "task started");

    for (;;) {
        // wait for PPP before doing anything
        if (!ppp_service_is_connected()) {
            osDelay(500);
            continue;
        }

        if (!connected) {
            mqtt_cleanup();

            mqtt_client = mqtt_client_new();
            if (mqtt_client == NULL) {
                log_error(TAG, "mqtt_client_new failed");
                osDelay(MQTT_RECONNECT_DELAY_MS);
                continue;
            }

            mqtt_set_inpub_callback(mqtt_client, mqtt_incoming_publish_cb,
                                    mqtt_incoming_data_cb, NULL);

            log_info(TAG, "resolving broker: %s", MQTT_BROKER_HOST);

            ip_addr_t broker_ip;
            err_t err = dns_gethostbyname(MQTT_BROKER_HOST, &broker_ip,
                                          dns_resolve_cb, NULL);

            if (err == ERR_OK) {
                dns_resolve_cb(MQTT_BROKER_HOST, &broker_ip, NULL);
            } else if (err == ERR_INPROGRESS) {
                log_info(TAG, "DNS in progress, waiting...");
            } else {
                log_error(TAG, "dns_gethostbyname failed: %d", err);
                mqtt_cleanup();
                osDelay(MQTT_RECONNECT_DELAY_MS);
                continue;
            }

            uint32_t flags = osThreadFlagsWait(0x03, osFlagsWaitAny,
                                               MQTT_RECONNECT_DELAY_MS * 4);
            if (flags & 0x02) {
                log_warn(TAG, "connect failed, retry in %dms", MQTT_RECONNECT_DELAY_MS);
                mqtt_cleanup();
                osDelay(MQTT_RECONNECT_DELAY_MS);
            }
        } else {
            osDelay(1000);
        }
    }
}

void mqtt_service_init(void) {
    log_info(TAG, "init");
    mqtt_task_handle = osThreadNew(mqtt_service_task, NULL, &mqtt_task_attr);
}

bool mqtt_service_is_connected(void) {
    return connected;
}

bool mqtt_service_publish(const char *topic, const void *payload,
                          uint16_t len, uint8_t qos, uint8_t retain) {
    if (!connected || mqtt_client == NULL) {
        log_warn(TAG, "not connected, skip publish");
        return false;
    }

    err_t err = mqtt_publish(mqtt_client, topic, payload, len, qos, retain, NULL, NULL);
    if (err != ERR_OK) {
        log_warn(TAG, "publish failed: %d", err);
        return false;
    }

    log_debug(TAG, "published to %s", topic);
    return true;
}

void mqtt_service_register_incoming_cb(mqtt_incoming_cb_t cb) {
    incoming_cb = cb;
}

void mqtt_service_stop(void) {
    mqtt_cleanup();
    log_info(TAG, "stopped");
}