#ifndef MQTT_SERVICE_H
#define MQTT_SERVICE_H

#include <stdint.h>
#include <stdbool.h>
#include "app_config.h"

typedef void (*mqtt_incoming_cb_t)(const char *topic, const uint8_t *payload, uint16_t len);

void mqtt_service_init(void);
bool mqtt_service_is_connected(void);
bool mqtt_service_publish(const char *topic, const void *payload, uint16_t len, uint8_t qos, uint8_t retain);
void mqtt_service_register_incoming_cb(mqtt_incoming_cb_t cb);

#endif