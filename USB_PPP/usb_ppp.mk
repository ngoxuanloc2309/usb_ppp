# # Base directories
# USB_PPP_DIR    = USB_PPP
# TINYUSB_DIR    = $(USB_PPP_DIR)/lib/tinyusb
# TINYUSB_SRC    = $(TINYUSB_DIR)/src
# TINYUSB_PORT   = $(TINYUSB_SRC)/portable/st/stm32_fsdev

# # App sources
# APP_FILES = \
#     $(USB_PPP_DIR)/app/app.c

# # Component sources
# COMPONENT_FILES = \
#     $(USB_PPP_DIR)/components/usb_host/usb_ppp_host.c \
#     $(USB_PPP_DIR)/components/modem/modem_at.c \

# # Services sources (empty for now)
# SERVICES_FILES = \
# 	$(USB_PPP_DIR)/services/logger/logger.c \

# # TinyUSB core - host only, no device
# TINYUSB_FILES = \
#     $(TINYUSB_SRC)/tusb.c \
#     $(TINYUSB_SRC)/common/tusb_fifo.c \
#     $(TINYUSB_SRC)/host/usbh.c \
#     $(TINYUSB_SRC)/host/hub.c \
#     $(TINYUSB_SRC)/class/cdc/cdc_host.c \
#     $(TINYUSB_PORT)/hcd_stm32_fsdev.c \
#     $(TINYUSB_PORT)/fsdev_common.c

# # All sources
# USB_PPP_SOURCES = \
#     $(APP_FILES) \
#     $(COMPONENT_FILES) \
#     $(SERVICES_FILES) \
#     $(TINYUSB_FILES)

# # Include paths
# USB_PPP_INCLUDES = \
#     -I$(USB_PPP_DIR)/app \
#     -I$(USB_PPP_DIR)/components/usb_host \
#     -I$(USB_PPP_DIR)/components/modem \
# 	-I$(USB_PPP_DIR)/services/logger \
#     -I$(TINYUSB_SRC) \
#     -I$(TINYUSB_DIR)/lib/CMSIS_5/CMSIS/Core/Include

# # Compiler flags
# USB_PPP_CFLAGS = \
#     -DCFG_TUSB_MCU=OPT_MCU_STM32H5 

# Base directories
USB_PPP_DIR   = USB_PPP
TINYUSB_DIR   = $(USB_PPP_DIR)/lib/tinyusb
TINYUSB_SRC   = $(TINYUSB_DIR)/src
TINYUSB_PORT  = $(TINYUSB_SRC)/portable/st/stm32_fsdev
LWIP_DIR      = $(USB_PPP_DIR)/lib/lwip
LWIP_SRC      = $(LWIP_DIR)/src

# App
APP_FILES = \
    $(USB_PPP_DIR)/app/app.c

# Components
COMPONENT_FILES = \
    $(USB_PPP_DIR)/components/usb_host/usb_ppp_host.c \
    $(USB_PPP_DIR)/components/modem/modem_at.c \
    $(USB_PPP_DIR)/components/lwip_port/sys_arch_cfg.c \

# Services
SERVICES_FILES = \
    $(USB_PPP_DIR)/services/logger/logger.c \
    $(USB_PPP_DIR)/services/ppp/ppp_service.c \
    $(USB_PPP_DIR)/services/mqtt/mqtt_service.c \

# TinyUSB
TINYUSB_FILES = \
    $(TINYUSB_SRC)/tusb.c \
    $(TINYUSB_SRC)/common/tusb_fifo.c \
    $(TINYUSB_SRC)/host/usbh.c \
    $(TINYUSB_SRC)/host/hub.c \
    $(TINYUSB_SRC)/class/cdc/cdc_host.c \
    $(TINYUSB_PORT)/hcd_stm32_fsdev.c \
    $(TINYUSB_PORT)/fsdev_common.c

# LwIP core
LWIP_CORE_FILES = \
    $(LWIP_SRC)/core/init.c \
    $(LWIP_SRC)/core/def.c \
    $(LWIP_SRC)/core/dns.c \
    $(LWIP_SRC)/core/inet_chksum.c \
    $(LWIP_SRC)/core/ip.c \
    $(LWIP_SRC)/core/mem.c \
    $(LWIP_SRC)/core/memp.c \
    $(LWIP_SRC)/core/netif.c \
    $(LWIP_SRC)/core/pbuf.c \
    $(LWIP_SRC)/core/raw.c \
    $(LWIP_SRC)/core/stats.c \
    $(LWIP_SRC)/core/sys.c \
    $(LWIP_SRC)/core/altcp.c \
    $(LWIP_SRC)/core/altcp_alloc.c \
    $(LWIP_SRC)/core/altcp_tcp.c \
    $(LWIP_SRC)/core/tcp.c \
    $(LWIP_SRC)/core/tcp_in.c \
    $(LWIP_SRC)/core/tcp_out.c \
    $(LWIP_SRC)/core/timeouts.c \
    $(LWIP_SRC)/core/udp.c \
    $(LWIP_SRC)/core/ipv4/icmp.c \
    $(LWIP_SRC)/core/ipv4/igmp.c \
    $(LWIP_SRC)/core/ipv4/ip4.c \
    $(LWIP_SRC)/core/ipv4/ip4_addr.c \
    $(LWIP_SRC)/core/ipv4/ip4_frag.c \
    $(LWIP_SRC)/api/api_lib.c \
    $(LWIP_SRC)/api/api_msg.c \
    $(LWIP_SRC)/api/err.c \
    $(LWIP_SRC)/api/if_api.c \
    $(LWIP_SRC)/api/netbuf.c \
    $(LWIP_SRC)/api/netdb.c \
    $(LWIP_SRC)/api/netifapi.c \
    $(LWIP_SRC)/api/sockets.c \
    $(LWIP_SRC)/api/tcpip.c \
    $(LWIP_SRC)/apps/mqtt/mqtt.c \

# LwIP PPP
PPP_FILES = \
    $(LWIP_SRC)/netif/ppp/ppp.c \
    $(LWIP_SRC)/netif/ppp/pppos.c \
    $(LWIP_SRC)/netif/ppp/pppapi.c \
    $(LWIP_SRC)/netif/ppp/pppcrypt.c \
    $(LWIP_SRC)/netif/ppp/auth.c \
    $(LWIP_SRC)/netif/ppp/chap-new.c \
    $(LWIP_SRC)/netif/ppp/chap-md5.c \
    $(LWIP_SRC)/netif/ppp/chap_ms.c \
    $(LWIP_SRC)/netif/ppp/demand.c \
    $(LWIP_SRC)/netif/ppp/eap.c \
    $(LWIP_SRC)/netif/ppp/ecp.c \
    $(LWIP_SRC)/netif/ppp/eui64.c \
    $(LWIP_SRC)/netif/ppp/fsm.c \
    $(LWIP_SRC)/netif/ppp/ipcp.c \
    $(LWIP_SRC)/netif/ppp/ipv6cp.c \
    $(LWIP_SRC)/netif/ppp/lcp.c \
    $(LWIP_SRC)/netif/ppp/magic.c \
    $(LWIP_SRC)/netif/ppp/mppe.c \
    $(LWIP_SRC)/netif/ppp/multilink.c \
    $(LWIP_SRC)/netif/ppp/upap.c \
    $(LWIP_SRC)/netif/ppp/utils.c \
    $(LWIP_SRC)/netif/ppp/vj.c \
    $(LWIP_SRC)/netif/ppp/polarssl/md5.c

# LwIP sys_arch
LWIP_SYS_FILES = \
    $(LWIP_DIR)/system/OS/sys_arch.c

# All sources
USB_PPP_SOURCES = \
    $(APP_FILES) \
    $(COMPONENT_FILES) \
    $(SERVICES_FILES) \
    $(TINYUSB_FILES) \
    $(LWIP_CORE_FILES) \
    $(PPP_FILES) \
    $(LWIP_SYS_FILES)

# Include paths
USB_PPP_INCLUDES = \
    -I$(USB_PPP_DIR)/components/lwip_port \
    -I$(USB_PPP_DIR)/app \
    -I$(USB_PPP_DIR)/components/usb_host \
    -I$(USB_PPP_DIR)/components/modem \
    -I$(USB_PPP_DIR)/services/logger \
    -I$(USB_PPP_DIR)/services/ppp \
    -I$(USB_PPP_DIR)/services/mqtt \
    -I$(TINYUSB_SRC) \
    -I$(TINYUSB_DIR)/lib/CMSIS_5/CMSIS/Core/Include \
    -I$(LWIP_SRC)/include \
    -I$(LWIP_DIR)/system \
    -I$(LWIP_DIR)/system/arch

# Compiler flags
USB_PPP_CFLAGS = \
    -DCFG_TUSB_MCU=OPT_MCU_STM32H5 \
    -DPAP_SUPPORT=1 \
    -DCHAP_SUPPORT=1 