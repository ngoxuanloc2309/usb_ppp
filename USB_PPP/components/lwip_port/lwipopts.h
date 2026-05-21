#ifndef LWIPOPTS_H
#define LWIPOPTS_H

#include "app_config.h"

/* NO SYS: 0 = use OS */
#define NO_SYS                      0
#define SYS_LIGHTWEIGHT_PROT        1
#define LWIP_NETCONN                1
#define LWIP_SOCKET                 1

/* Memory */
#define MEM_ALIGNMENT               4
#define MEM_SIZE                    (32 * 1024)
#define MEMP_NUM_PBUF               16
#define MEMP_NUM_TCP_SEG            16
#define MEMP_NUM_SYS_TIMEOUT        10
#define MEMP_NUM_NETBUF             8
#define MEMP_NUM_NETCONN            8
#define MEMP_NUM_PPP_PCB            1

/* Pbuf */
#define PBUF_POOL_SIZE              16
#define PBUF_POOL_BUFSIZE           1600

/* TCP */
#define LWIP_TCP                    1
#define TCP_MSS                     1460
#define TCP_WND                     (4 * TCP_MSS)
#define TCP_SND_BUF                 (4 * TCP_MSS)
#define TCP_SND_QUEUELEN            8

/* UDP */
#define LWIP_UDP                    1

/* ICMP */
#define LWIP_ICMP                   1

/* DNS */
#define LWIP_DNS                    1

/* PPP */
#define PPP_SUPPORT                 1
#define PPPOS_SUPPORT               1
#define PPP_IPV4_SUPPORT            1
#define PPP_IPV6_SUPPORT            0
#define PAP_SUPPORT                 1
#define CHAP_SUPPORT                1
#define PPP_NOTIFY_PHASE            1
#define PPP_MTU                     1500
#define PPP_MRU                     1500

/* Disable Ethernet */
#define LWIP_ARP                    0
#define LWIP_ETHERNET               0
#define LWIP_DHCP                   0
#define LWIP_AUTOIP                 0

/* Stats */
#define LWIP_STATS                  0

/* Checksum */
#define CHECKSUM_BY_HARDWARE        0

/* OS */
#define TCPIP_THREAD_NAME           "lwip"
#define TCPIP_THREAD_STACKSIZE      1024
#define TCPIP_MBOX_SIZE             8
#define TCPIP_THREAD_PRIO           osPriorityAboveNormal
#define DEFAULT_THREAD_STACKSIZE    512
#define DEFAULT_RAW_RECVMBOX_SIZE   8
#define DEFAULT_UDP_RECVMBOX_SIZE   8
#define DEFAULT_TCP_RECVMBOX_SIZE   8
#define DEFAULT_ACCEPTMBOX_SIZE     8

/* Debug */
#define LWIP_DEBUG                  0
#define PPP_DEBUG                   LWIP_DBG_ON
#define LCP_DEBUG                   LWIP_DBG_ON
#define IPCP_DEBUG                  LWIP_DBG_ON
#define PAP_DEBUG                   LWIP_DBG_ON
#define CHAP_DEBUG                  LWIP_DBG_ON

/*Configure NAK*/
// #define PPP_OUR_NAME                "STM32"
#define VJ_SUPPORT                  0

#define LWIP_IPV4    1
#define PPP_IPV4_SUPPORT    1

#endif