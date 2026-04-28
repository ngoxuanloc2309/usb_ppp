# Base directories
USB_PPP_DIR    = USB_PPP
TINYUSB_DIR    = $(USB_PPP_DIR)/lib/tinyusb
TINYUSB_SRC    = $(TINYUSB_DIR)/src
TINYUSB_PORT   = $(TINYUSB_SRC)/portable/st/stm32_fsdev

# App sources
APP_FILES = \
    $(USB_PPP_DIR)/app/app.c

# Component sources
COMPONENT_FILES = \
    $(USB_PPP_DIR)/components/usb_host/usb_ppp_host.c \
    $(USB_PPP_DIR)/components/modem/modem_at.c \

# Services sources (empty for now)
SERVICES_FILES = \
	$(USB_PPP_DIR)/services/logger/logger.c \

# TinyUSB core - host only, no device
TINYUSB_FILES = \
    $(TINYUSB_SRC)/tusb.c \
    $(TINYUSB_SRC)/common/tusb_fifo.c \
    $(TINYUSB_SRC)/host/usbh.c \
    $(TINYUSB_SRC)/host/hub.c \
    $(TINYUSB_SRC)/class/cdc/cdc_host.c \
    $(TINYUSB_PORT)/hcd_stm32_fsdev.c \
    $(TINYUSB_PORT)/fsdev_common.c

# All sources
USB_PPP_SOURCES = \
    $(APP_FILES) \
    $(COMPONENT_FILES) \
    $(SERVICES_FILES) \
    $(TINYUSB_FILES)

# Include paths
USB_PPP_INCLUDES = \
    -I$(USB_PPP_DIR)/app \
    -I$(USB_PPP_DIR)/components/usb_host \
    -I$(USB_PPP_DIR)/components/modem \
	-I$(USB_PPP_DIR)/services/logger \
    -I$(TINYUSB_SRC) \
    -I$(TINYUSB_DIR)/lib/CMSIS_5/CMSIS/Core/Include

# Compiler flags
USB_PPP_CFLAGS = \
    -DCFG_TUSB_MCU=OPT_MCU_STM32H5 