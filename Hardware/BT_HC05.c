

#include "BT_HC05.h"

void BT_HC05_Send(uint8_t * buf, uint16_t len) {
    int idx = 0;
    for (idx = 0; idx < len; idx++) {
        while (!TXSTAbits.TRMT); //TODO: Exit on long time
        TXREG = buf[idx];
        while (TXSTAbits.TRMT); //TODO: Exit on long time
    }
    return;
}

void BT_HC05_SendChar(uint8_t buf) {
    while (!TXSTAbits.TRMT); //TODO: Exit on long time
    TXREG = buf;
    while (TXSTAbits.TRMT); //TODO: Exit on long time
    return;
}

void BT_HC05_Init(void) {
    TRIS_BT_KEY = 0;
    TRIS_RST = 0;

    BT_KEY = 1;
    RST = 0;

    

}

void BT_HC05_Reset(void) {
    RST = 0;
    __delay_ms(10);
    RST = 1;
}

void BT_HC05_CommandMode(void) {
    char * cmd = "AT+UART=38400,0,0\r\n";
    char * ok = "OK";

    BT_KEY = 1;
    RST = 0;
    //BT_HC05_Reset();
    //__delay_ms(1000);
    while (1) {
        PIC16F1829_InitUart(38400);
        BT_HC05_Send((uint8_t*) cmd, strlen(cmd));
        __delay_ms(1000);
        if (strstr((void*) FIFO, ok) != NULL) {
            //LED_DEBUG = !LED_DEBUG;
            break;
        }
    }
    BT_HC05_Send((uint8_t*) "AT+RESET\r\n", strlen("AT+RESET\r\n"));
    BT_KEY = 0;
    RST = 1;
    
    PIC16F1829_InitUart(38400);
}


