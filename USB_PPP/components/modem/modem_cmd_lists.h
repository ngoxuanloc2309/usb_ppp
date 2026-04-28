#ifndef MODEM_CMD_LIST_H
#define MODEM_CMD_LIST_H

#define MODEM_CMD_ATE0              "ATE0\r\n"
#define MODEM_CMD_CPIN              "AT+CPIN?\r\n"
#define MODEM_CMD_CSQ               "AT+CSQ\r\n"
#define MODEM_CMD_CGATT             "AT+CGATT=1\r\n"
#define MODEM_CMD_CGDCONT           "AT+CGDCONT=1,\"IP\",\"%s\"\r\n"
#define MODEM_CMD_DIAL              "ATD*99#\r\n"

#define MODEM_RESP_OK               "OK"
#define MODEM_RESP_CONNECT          "CONNECT"
#define MODEM_RESP_ERROR            "ERROR"
#define MODEM_RESP_READY            "READY"

#endif