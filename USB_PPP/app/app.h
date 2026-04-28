#ifndef APP_H
#define APP_H

#include "cmsis_os2.h"
#include "app_config.h"

void app_init(void);
void app_task(void *arg);

#endif