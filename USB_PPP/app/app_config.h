#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include <stdint.h>
#include <stdbool.h>
#include "cmsis_os2.h"

/* System clock */
#define APP_SYS_CLOCK_HZ            250000000UL

/* Task stack sizes (in words) */
#define APP_TASK_STACK_SIZE         512
#define USB_HOST_TASK_STACK_SIZE    1024
#define MODEM_AT_TASK_STACK_SIZE    512
#define PPP_SERVICE_TASK_STACK_SIZE 1024

/* Task priorities */
#define APP_TASK_PRIORITY           osPriorityNormal
#define USB_HOST_TASK_PRIORITY      osPriorityHigh
#define MODEM_AT_TASK_PRIORITY      osPriorityNormal
#define PPP_SERVICE_TASK_PRIORITY   osPriorityNormal

/* USB */
#define USB_RH_PORT                 0

/* Modem */
#define MODEM_APN                   ""
#define MODEM_AT_TIMEOUT_MS         3000
#define MODEM_AT_BUF_SIZE           256

/* PPP */
#define PPP_INPUT_BUF_SIZE          1500

/* Debug */
#define FREE_RTOS                   1     //logger a Nhan
#define APP_DEBUG_ENABLE            1

#endif