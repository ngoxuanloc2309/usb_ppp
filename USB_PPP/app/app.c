#include "app.h"
#include "usb_ppp_host.h"
#include "modem_at.h"
#include "logger.h"
#include <string.h>
#include "usart.h"

#define TAG "APP"

static osThreadId_t app_task_handle;
static const osThreadAttr_t app_task_attr = {
    .name       = "app_task",
    .stack_size = APP_TASK_STACK_SIZE * 4,
    .priority   = APP_TASK_PRIORITY
};

static void uart_log_write(const char *s) {
    HAL_UART_Transmit(&huart3, (uint8_t *)s, strlen(s), HAL_MAX_DELAY);
}

int __io_putchar(int ch) {
    HAL_UART_Transmit(&huart3, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}

static void on_ppp_ready(void) {
    osThreadFlagsSet(app_task_handle, 0x01);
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
        uint32_t flags = osThreadFlagsWait(0x01, osFlagsWaitAny, osWaitForever);
        if (flags & 0x01) {
            log_info(TAG, "PPP ready, starting ppp_service");
            // goi ppp_service after
        }
    }
}

/*USB IRQ Handler*/
void USB_DRD_FS_IRQHandler(void)
{
  /* USER CODE BEGIN USB_DRD_FS_IRQn 0 */
  tuh_int_handler(0, true);
  /* USER CODE END USB_DRD_FS_IRQn 0 */
}