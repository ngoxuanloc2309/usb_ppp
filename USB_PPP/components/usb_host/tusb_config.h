#ifndef TUSB_CONFIG_H
#define TUSB_CONFIG_H

#include "app_config.h"

#ifndef CFG_TUSB_MCU
#error CFG_TUSB_MCU must be defined in Makefile
#endif

#define CFG_TUSB_OS               OPT_OS_FREERTOS
#define CFG_TUSB_DEBUG            0

#ifndef CFG_TUH_MEM_SECTION
#define CFG_TUH_MEM_SECTION
#endif

#ifndef CFG_TUH_MEM_ALIGN
#define CFG_TUH_MEM_ALIGN         __attribute__((aligned(4)))
#endif

/* Host enable */
#define CFG_TUH_ENABLED           1
#define CFG_TUH_MAX_SPEED         OPT_MODE_DEFAULT_SPEED

#ifndef BOARD_TUH_RHPORT
#define BOARD_TUH_RHPORT          USB_RH_PORT
#endif

#ifndef BOARD_TUH_MAX_SPEED
#define BOARD_TUH_MAX_SPEED       OPT_MODE_DEFAULT_SPEED
#endif

/* Enumeration buffer */
#define CFG_TUH_ENUMERATION_BUFSIZE 512

/* Disable unused classes */
#define CFG_TUH_HUB               0
#define CFG_TUH_HID               0
#define CFG_TUH_MSC               0
#define CFG_TUH_VENDOR            0

/* CDC enable */
#define CFG_TUH_CDC               1
#define CFG_TUH_CDC_TX_BUFSIZE    MODEM_AT_BUF_SIZE
#define CFG_TUH_CDC_RX_BUFSIZE    MODEM_AT_BUF_SIZE
#define CFG_TUH_CDC_TX_EPSIZE     64
#define CFG_TUH_CDC_RX_EPSIZE     64

/* Line control on enum */
#define CFG_TUH_CDC_LINE_CONTROL_ON_ENUM \
    (CDC_CONTROL_LINE_STATE_DTR | CDC_CONTROL_LINE_STATE_RTS)

#define CFG_TUH_CDC_LINE_CODING_ON_ENUM \
    {115200, CDC_LINE_CODING_STOP_BITS_1, CDC_LINE_CODING_PARITY_NONE, 8}

/* Quectel EC600 via CH34X driver reuse */
#define CFG_TUH_CDC_FTDI          0
#define CFG_TUH_CDC_CP210X        0
#define CFG_TUH_CDC_PL2303        0
#define CFG_TUH_CDC_CH34X         1

#define CFG_TUH_CDC_CH34X_VID_PID_LIST \
    {0x2C7C, 0x6002},  \
    {0x1a86, 0x5523},  \
    {0x1a86, 0x7522},  \
    {0x1a86, 0x7523},  \
    {0x4348, 0x5523},  \
    {0x2184, 0x0057},  \
    {0x9986, 0x7523}

#define CFG_TUH_DEVICE_MAX        3

#define CFG_TUSB_DEBUG  0//2

#endif