

#include "Commands.h"

#define messageLen  64
uint8_t message[messageLen] = {0};
int16_t len = 0;
uint16_t total = 0;
uint8_t precentage = 0;
uint8_t power = 0;
uint8_t chk = 0;

int8_t Cmd_Response(uint8_t ch) {
    memset((void*) message, 0, messageLen);
    if (ch == 'A' || ch == 'a') {
        len = 0;
        chk = 0;
        message[len++] = 0xAF;
        message[len] = 0x0E;
        chk += message[len++];
        message[len] = ((uint8_t) (VBT >> 8)) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) VBT) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) (MotorVoltageL >> 8)) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) MotorVoltageL) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) (MotorVoltageR >> 8)) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) MotorVoltageR) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) (Temperature >> 8)) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) Temperature) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) (FVR >> 8)) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) FVR) & 0xFF;
        chk += message[len++];
        precentage = (uint8_t) ((float) INVALID_RECEIVED_COUNT / RECEIVED_COUNT * 1000.0f);
        if (RECEIVED_COUNT <= UINT16_MAX) {
            power = 1;
            total = (uint16_t) RECEIVED_COUNT;
        } else if (RECEIVED_COUNT <= 1024ULL * 1024 * 1024) {
            power = 2;
            total = (uint16_t) RECEIVED_COUNT / 1024 / 1024;
        } else {
            power = 3;
            total = (uint16_t) RECEIVED_COUNT / 1024 / 1024 / 1024;
        }
        message[len] = ((uint8_t) (total >> 8)) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) total) & 0xFF;
        chk += message[len++];
        message[len] = precentage;
        chk += message[len++];
        message[len] = power;
        chk += message[len++];
        message[len++] = chk;
        message[len++] = 0xFA;
        //len = sprintf(message, "%02X%04X%04X%04X%04X%04X\n", 5, VBT, MotorVoltageL, MotorVoltageR, Temperature, FVR);
        BT_HC05_Send((uint8_t*) message, (uint16_t) len);
    } else if (ch == 'B' || ch == 'b') {
        len = 0;
        chk = 0;
        message[len++] = 0xAF;
        message[len] = 0x06;
        chk += message[len++];
        message[len] = ((uint8_t) (VBT >> 8)) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) VBT) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) (MotorVoltageL >> 8)) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) MotorVoltageL) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) (MotorVoltageR >> 8)) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) MotorVoltageR) & 0xFF;
        chk += message[len++];
        message[len++] = chk;
        message[len++] = 0xFA;
        //len = sprintf(message, "%02u,Vbat:%02u,Mvl:%02u,Mvr:%02u\n", 3, VBT, MotorVoltageL, MotorVoltageR);
        BT_HC05_Send((uint8_t*) message, (uint16_t) len);
    } else if (ch == 'L' || ch == 'l') {
        len = 0;
        chk = 0;
        message[len++] = 0xAF;
        message[len] = 0x02;
        chk += message[len++];
        message[len] = 'L' ; //Below 3.0 volt
        chk += message[len++];
        message[len++] = chk;
        message[len++] = 0xFA;
        //len = sprintf(message, "%02u,Vbat:%02u,Mvl:%02u,Mvr:%02u\n", 3, VBT, MotorVoltageL, MotorVoltageR);
        BT_HC05_Send((uint8_t*) message, (uint16_t) len);
    } else if (ch == 'F' || ch == 'f') {
        len = 0;
        chk = 0;
        message[len++] = 0xAF;
        message[len] = 0x02;
        chk += message[len++];
        message[len] = 'F' ; //Stopped, Finished
        chk += message[len++];
        message[len++] = chk;
        message[len++] = 0xFA;
        //len = sprintf(message, "%02u,Vbat:%02u,Mvl:%02u,Mvr:%02u\n", 3, VBT, MotorVoltageL, MotorVoltageR);
        BT_HC05_Send((uint8_t*) message, (uint16_t) len);
    } else if (ch == 'T' || ch == 't') {
        len = 0;
        chk = 0;
        message[len++] = 0xAF;
        message[len] = 0x02;
        chk += message[len++];
        message[len] = ((uint8_t) (VBT >> 8)) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) VBT) & 0xFF;
        chk += message[len++];
        message[len++] = chk;
        message[len++] = 0xFA;
        //len = sprintf(message, "%02X%04X\n", 1, VBT);
        BT_HC05_Send((uint8_t*) message, (uint16_t) len);
    } else if (ch == 'M' || ch == 'm') {
        len = 0;
        chk = 0;
        message[len++] = 0xAF;
        message[len] = 0x04;
        chk += message[len++];
        message[len] = ((uint8_t) (MotorVoltageL >> 8)) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) MotorVoltageL) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) (MotorVoltageR >> 8)) & 0xFF;
        chk += message[len++];
        message[len] = ((uint8_t) MotorVoltageR) & 0xFF;
        chk += message[len++];
        message[len++] = chk;
        message[len++] = 0xFA;
        //len = sprintf(message, "%02X%04X%04X\n", 2, MotorVoltageL, MotorVoltageR);
        BT_HC05_Send((uint8_t*) message, (uint16_t) len);
    }
    return 1; //success
}

int8_t Cmd_Process(void) {
    //    if (FIFO_IDX_WRITE < 9) {
    //        return -1;
    //    }
    uint8_t FIFO_tmp[FIFO_LEN] = {0};
    uint8_t param [8] = {0};
    uint16_t idxFifo = 0;
    uint16_t idxPreamble = 0;
    uint16_t tdx = 0;
    uint16_t idxParam = 0;
    uint16_t dutyL = 0, dutyR = 0;
    uint8_t size = 0;
    uint8_t found = 0;
    uint8_t chk = 0;
    //while (FIFO[idxFifo] != 0 && idxFifo < FIFO_END) {
    while (LOCK == 1) {
        __delay_us(1);
    }
    //LOCK = 1;
    while (idxFifo < FIFO_END) {
        FIFO_tmp[idxFifo] = FIFO[idxFifo];
        if (FIFO_tmp[idxFifo] == 0xAF) {
            found = 1;
            idxPreamble = idxFifo;
        }
        idxFifo++;
    }
    //LOCK = 0;
    if (!found) {
        //        BT_HC05_Send((uint8_t*) "NO COMMAND\n", strlen("NO COMMAND\n"));
        return -1;
    }
    //FILLED LOCAL BUF
    if (idxPreamble + 1 <= FIFO_END) {
        size = FIFO_tmp[idxPreamble + 1];
    } else {
        size = FIFO_tmp[0];
    }
    if (size > FIFO_MAX_PACKET_SIZE || size <= 0) {
//                BT_HC05_Send((uint8_t*) "INVALID COMMAND\n", strlen("INVALID COMMAND\n"));
        return -1;
    }
    idxFifo = idxPreamble + 2;
    if (idxFifo > FIFO_END) {
        idxFifo = 0;
    }
    if (size == 0x01) {
        switch (FIFO_tmp[idxFifo]) {
            case 'A':
            case 'a'://ALL
            case 'B':
            case 'b'://BOTH
            case 'M':
            case 'm'://MOTORS
            case 'T':
            case 't'://BAT
                Cmd_Response(FIFO_tmp[idxFifo]);
                return 1; //success
            default:
//                                BT_HC05_Send((uint8_t*) "INVALID COMMAND\n", strlen("INVALID COMMAND\n"));
                return -1;
        }
    }
    for (tdx = 0, idxParam = 0; tdx < size + 1; tdx++, idxParam++, idxFifo++) {
        if (idxFifo > FIFO_END) {
            idxFifo = 0;
        }
        if (idxParam == 2) {
            dutyL = (((uint16_t) param[0] << 8)&0xFF00) | param[1];
        }
        if (idxParam == 4) {
            dutyR = (((uint16_t) param[2] << 8)&0xFF00) | param[3];
            param[idxParam] = FIFO_tmp[idxFifo];
            break;
        }
        param[idxParam] = FIFO_tmp[idxFifo];
        chk += param[idxParam];
    }
    chk += size;
    if (chk != param[idxParam]) {
        //        memset((void*) message, 0, messageLen);
        //        len = sprintf(message, "\nInValid CHKCALC:%02X,CHK%02X,%02X,%02X,%02X,%02X,%02X\n", chk, param[idxParam], param[0], param[1], param[2], param[3], param[4]);
        //        BT_HC05_Send((uint8_t*) message, (uint16_t) len);
        return -2;
    }

    //Calculate Duty
#ifdef P_CHANNEL_MOSFET_IS_USED
    uint16_t dutyCycleLM = (uint16_t) ((float) (PR2 + 1)* 4.0f * ((float) (10000 - dutyL) / 10000)); //TMR2 IS USED to generate PWM
    ////uint16_t dutyCycleRM = (uint16_t) ((float) (PR4 + 1)* 4.0f * ((float) (10000 - dutyR) / 10000));//TMR4 is used to generate PWM
    uint16_t dutyCycleRM = (uint16_t) ((float) (PR2 + 1)* 4.0f * ((float) (10000 - dutyR) / 10000)); //TMR2 IS USED to generate PWM
    CCP1CONbits.DC1B = (uint8_t) (dutyCycleLM & 0x03);
    CCPR1L = (uint8_t) ((dutyCycleLM >> 2)& 0xFF);
    CCP2CONbits.DC2B = (uint8_t) (dutyCycleRM & 0x03);
    CCPR2L = (uint8_t) ((dutyCycleRM >> 2)& 0xFF);
#elif N_CHANNEL_MOSFET_IS_USED
    uint16_t dutyCycleLM = (uint16_t) ((float) (PR2 + 1)* 4.0f * ((float) dutyL / 10000)); //TMR2 IS USED to generate PWM
    ////uint16_t dutyCycleRM = (uint16_t) ((float) (PR4 + 1)* 4.0f * ((float) dutyR / 10000));//TMR4 IS USED to generate PWM
    uint16_t dutyCycleRM = (uint16_t) ((float) (PR2 + 1)* 4.0f * ((float) dutyR / 10000)); //TMR2 IS USED to generate PWM
    CCP1CONbits.DC1B = (uint8_t) (dutyCycleLM & 0x03);
    CCPR1L = (uint8_t) ((dutyCycleLM >> 2)& 0xFF);
    CCP2CONbits.DC2B = (uint8_t) (dutyCycleRM & 0x03);
    CCPR2L = (uint8_t) ((dutyCycleRM >> 2)& 0xFF);
#endif
    //
    //    memset((void*) message, 0, messageLen);
    //    len = sprintf(message, "\nD:%04u,%04u\n", dutyCycleLM,dutyCycleRM);
    //    BT_HC05_Send((uint8_t*) message, (uint16_t) len);
    
    
    return 1; //success
}
//1- PWM eecp2 is off
//2- STOP button didn't stop PWM
//3- noise on mosfet gate