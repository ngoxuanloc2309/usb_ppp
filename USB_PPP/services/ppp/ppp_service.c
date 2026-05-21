#include "ppp_service.h"
#include "usb_ppp_host.h"
#include "netif/ppp/pppos.h"
#include "netif/ppp/pppapi.h"
#include "lwip/tcpip.h"
#include "lwip/dns.h"
#include "lwip/mem.h"
#include "lwip/pbuf.h"
#include "logger.h"
#include <string.h>

#define TAG "PPP_SERVICE"

static ppp_pcb         *ppp_ctrl  = NULL;
static struct netif     ppp_netif;
static bool             connected = false;

static osThreadId_t     ppp_task_handle;
static const osThreadAttr_t ppp_task_attr = {
    .name       = "ppp_svc",
    .stack_size = PPP_SERVICE_TASK_STACK_SIZE * 4,
    .priority   = PPP_SERVICE_TASK_PRIORITY
};

static osMessageQueueId_t ppp_rx_queue;

static osSemaphoreId_t tcpip_ready_sem = NULL;

typedef struct {
    uint8_t  data[PPP_INPUT_BUF_SIZE];
    uint32_t len;
} ppp_rx_msg_t;

typedef struct {
    ppp_pcb     *pcb;
    struct pbuf *pb;
} pppos_input_args_t;

static u32_t ppp_output_cb(ppp_pcb *pcb, const void *data, u32_t len, void *ctx);
static void  ppp_link_status_cb(ppp_pcb *pcb, int err_code, void *ctx);
static void  ppp_service_task(void *arg);
static void  tcpip_init_done_cb(void *arg);

static void tcpip_init_done_cb(void *arg) {
    (void)arg;
    log_info(TAG, "tcpip ready");
    osSemaphoreRelease(tcpip_ready_sem);
}

static u32_t ppp_output_cb(ppp_pcb *pcb, const void *data, u32_t len, void *ctx) {
    (void)pcb;
    (void)ctx;
    if (!usb_ppp_host_cdc_mounted()) return 0;
    tuh_cdc_write(usb_ppp_host_cdc_idx(), data, len);
    tuh_cdc_write_flush(usb_ppp_host_cdc_idx());
    return len;
}

static void ppp_link_status_cb(ppp_pcb *pcb, int err_code, void *ctx) {
    (void)ctx;
    (void)pcb;

    switch (err_code) {
        case PPPERR_NONE:
            connected = true;
            log_info(TAG, "connected");
            log_info(TAG, "IP: %s", ipaddr_ntoa(&ppp_netif.ip_addr));
            log_info(TAG, "GW: %s", ipaddr_ntoa(&ppp_netif.gw));
            log_info(TAG, "NM: %s", ipaddr_ntoa(&ppp_netif.netmask));
            // set DNS server
            ip_addr_t dns1, dns2;
            IP4_ADDR(&dns1, 8, 8, 8, 8);
            IP4_ADDR(&dns2, 8, 8, 4, 4);
            dns_setserver(0, &dns1);
            dns_setserver(1, &dns2);
            log_info(TAG, "DNS set: 8.8.8.8, 8.8.4.4");
            break;

        case PPPERR_CONNECT:
            connected = false;
            log_warn(TAG, "disconnected");
            break;

        case PPPERR_AUTHFAIL:
            connected = false;
            log_error(TAG, "auth failed");
            break;

        case PPPERR_PROTOCOL:
            connected = false;
            log_error(TAG, "protocol error");
            break;

        case PPPERR_PEERDEAD:
            connected = false;
            log_error(TAG, "peer dead");
            break;

        default:
            connected = false;
            log_error(TAG, "link error: %d", err_code);
            break;
    }
}

static void pppos_input_tcpip_cb(void *ctx) {
    pppos_input_args_t *args = (pppos_input_args_t *)ctx;
    pppos_input(args->pcb, (u8_t *)args->pb->payload, args->pb->len);
    pbuf_free(args->pb);
    mem_free(args);
}

static void ppp_service_task(void *arg) {
    (void)arg;
    log_info(TAG, "task started");

    ppp_rx_msg_t msg;

    for (;;) {
        if (osMessageQueueGet(ppp_rx_queue, &msg, NULL, osWaitForever) == osOK) {
            struct pbuf *pb = pbuf_alloc(PBUF_RAW, msg.len, PBUF_RAM);
            if (pb != NULL) {
                memcpy(pb->payload, msg.data, msg.len);
                pppos_input_args_t *args = mem_malloc(sizeof(pppos_input_args_t));
                if (args != NULL) {
                    args->pcb = ppp_ctrl;
                    args->pb  = pb;
                    tcpip_callback(pppos_input_tcpip_cb, args);
                } else {
                    pbuf_free(pb);
                    log_warn(TAG, "mem_malloc failed");
                }
            } else {
                log_warn(TAG, "pbuf_alloc failed");
            }
        }
    }
}

void ppp_service_init(void) {
    if(ppp_ctrl != NULL) {
        log_warn(TAG, "already initialized");
        return;
    }
    log_info(TAG, "init");
    tcpip_ready_sem = osSemaphoreNew(1, 0, NULL);
    tcpip_init(tcpip_init_done_cb, NULL);
    osSemaphoreAcquire(tcpip_ready_sem, osWaitForever); 
    log_info(TAG, "tcpip ready, starting PPPoS");

    ppp_rx_queue = osMessageQueueNew(8, sizeof(ppp_rx_msg_t), NULL);
    ppp_ctrl = pppos_create(&ppp_netif, ppp_output_cb, ppp_link_status_cb, NULL);
    if (ppp_ctrl == NULL) {
        log_error(TAG, "pppos_create failed");
        return;
    }
    ppp_set_default(ppp_ctrl);
    // ppp_opts_vj_enabled(ppp_ctrl, 0);
    ppp_connect(ppp_ctrl, 0);
    ppp_task_handle = osThreadNew(ppp_service_task, NULL, &ppp_task_attr);
    log_info(TAG, "PPPoS started");
}

void ppp_service_input(const uint8_t *data, uint32_t len) {
    if (ppp_ctrl == NULL) return;
    ppp_rx_msg_t msg;
    uint32_t copy_len = len < PPP_INPUT_BUF_SIZE ? len : PPP_INPUT_BUF_SIZE;
    memcpy(msg.data, data, copy_len);
    msg.len = copy_len;
    osMessageQueuePut(ppp_rx_queue, &msg, 0, 0);
}

bool ppp_service_is_connected(void) {
    return connected;
}

void ppp_service_stop(void) {
    if (ppp_ctrl != NULL) {
        ppp_close(ppp_ctrl, 0);
        ppp_ctrl = NULL;
    }
    connected = false;
    log_info(TAG, "PPP stopped");
}