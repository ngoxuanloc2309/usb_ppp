#include "sys_arch_cfg.h"

u32_t sys_now(void) {
    return osKernelGetTickCount();
}

u32_t sys_jiffies(void) {
    return osKernelGetTickCount();
}