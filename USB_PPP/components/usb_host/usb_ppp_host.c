#include "usb_ppp_host.h"
#include "usb.h"
#include "modem_at.h"
#include "ppp_service.h"
#include "app_config.h"
#include "logger.h"

#define TAG "USB_PPP_HOST"

static osThreadId_t usb_host_task_handle;
static const osThreadAttr_t usb_host_task_attr = {
    .name       = "usb_host",
    .stack_size = USB_HOST_TASK_STACK_SIZE * 4,
    .priority   = USB_HOST_TASK_PRIORITY
};

static bool    cdc_mounted = false;
static bool    ppp_mode    = false;
static uint8_t cdc_idx     = 0;

static void usb_host_task(void *arg);

void usb_ppp_host_init(void) {
    log_info(TAG, "init");
    usb_host_task_handle = osThreadNew(usb_host_task, NULL, &usb_host_task_attr);
}

bool usb_ppp_host_cdc_mounted(void) {
    return cdc_mounted;
}

uint8_t usb_ppp_host_cdc_idx(void) {
    return cdc_idx;
}

void usb_ppp_host_set_ppp_mode(bool enable) {
    ppp_mode = enable;
    log_info(TAG, "ppp mode: %s", enable ? "on" : "off");
}

static void usb_host_task(void *arg) {
    (void)arg;

    HCD_HandleTypeDef hhcd = {0};
    hhcd.Instance = USB_DRD_FS;
    HAL_HCD_MspInit(&hhcd);

    tusb_rhport_init_t host_init = {
        .role  = TUSB_ROLE_HOST,
        .speed = TUSB_SPEED_AUTO
    };

    if (!tusb_init(BOARD_TUH_RHPORT, &host_init)) {
        log_error(TAG, "tusb_init failed");
        vTaskSuspend(NULL);
    }

    log_info(TAG, "tusb_init ok");

    for (;;) {
        tuh_task();
    }
}

void tuh_mount_cb(uint8_t dev_addr) {
    log_info(TAG, "device mounted addr=%d", dev_addr);
}

void tuh_umount_cb(uint8_t dev_addr) {
    log_warn(TAG, "device unmounted addr=%d", dev_addr);
    cdc_mounted = false;
    ppp_mode    = false;
}

void tuh_cdc_mount_cb(uint8_t idx) {
    tuh_itf_info_t itf_info = {0};
    tuh_cdc_itf_get_info(idx, &itf_info);
    log_info(TAG, "CDC mounted idx=%d addr=%d itf=%d",
             idx, itf_info.daddr, itf_info.desc.bInterfaceNumber);

    if (itf_info.desc.bInterfaceNumber != 3) {
        log_warn(TAG, "ignore itf=%d, not AT port", itf_info.desc.bInterfaceNumber);
        cdc_mounted = false;
        return;
    }

    cdc_idx     = idx;
    cdc_mounted = true;
    modem_at_start();
}

void tuh_cdc_umount_cb(uint8_t idx) {
    tuh_itf_info_t itf_info = {0};
    tuh_cdc_itf_get_info(idx, &itf_info);
    log_warn(TAG, "CDC unmounted idx=%d addr=%d", idx, itf_info.daddr);
    cdc_mounted = false;
    ppp_mode    = false;
    usb_ppp_notify_disconnect();  // notify app layer
}

void tuh_cdc_rx_cb(uint8_t idx) {
    uint8_t  buf[MODEM_AT_BUF_SIZE];
    uint32_t count = tuh_cdc_read(idx, buf, sizeof(buf) - 1);
    if (count == 0) return;

    if (ppp_mode) {
        ppp_service_input(buf, count);
    } else {
        buf[count] = 0;
        log_debug(TAG, "RX[%d]: %s", idx, (char *)buf);
        modem_at_on_rx(buf, count);
    }
}