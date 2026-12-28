


#include "PIC16F1829.h"

//////////////////////////////////////
volatile uint16_t FIFO_IDX_WRITE = 0;
volatile uint8_t FIFO[FIFO_LEN] = {0};
volatile uint8_t LOCK = 0;
//////////////////////////////////////
static uint8_t ADC_OPTON = ADC_OPT_START + 1;
static uint16_t timeToClearWD = 0;
static uint8_t newPacketReceived = 0;
static uint8_t timeToReadReceivedBuf = 0;
//////////////////////////////////////
volatile uint16_t VBT = 4;
volatile uint16_t MotorVoltageL = 0;
volatile uint16_t MotorVoltageR = 0;
volatile uint16_t Temperature = 0;
volatile uint16_t FVR = 0;
//////////////////////////////////////
volatile uint64_t RECEIVED_COUNT = 0;
volatile uint64_t INVALID_RECEIVED_COUNT = 0;
static uint32_t RECEIVE_TIMEOUT = 0;
static uint16_t LOCK_DOWN_MOTORS_IS_ON = 0;
static uint16_t BLACKOUT_MOTORS_IS_ON = 0;


//////////////////////////////////////
float VBattery = 0;
uint8_t LowBat = 0;

void main(void) {
    //BT_HC05_Init();
    
    TRISCbits.TRISC3 = 1; //Disable the CCP1
    TRISCbits.TRISC5 = 1; //Disable the CCP2
    __delay_ms(10);
    /////////////////////////////INIT
    PIC16F1829_Init(); //First time,we should run this line, because of oscillator configuration to be set. 
    //BT_HC05_CommandMode();

    PIC16F1829_Blank_LED();
    /////////////////////////////
    while (1) {
        __delay_us(1);
        /////////////////////////////
        if (timeToReadReceivedBuf == 1 && newPacketReceived == 1 && !BLACKOUT_MOTORS_IS_ON) {//Meet every 100uSec
            if (Cmd_Process() == -2) {
                INVALID_RECEIVED_COUNT++;
            }
            RECEIVE_TIMEOUT = newPacketReceived = timeToReadReceivedBuf = 0;
        }
        /////////////////////////////
        if (timeToClearWD >= 2000) {//Meet every 200mSec
            /////////////////////////////
            __asm("clrwdt");
            //ASM CMD --> __asm("clrwdt"); // C CMD --> CLRWDT();
            timeToClearWD = 0;
            /////////////////////////////
            PIC16F1829_ADC_Start(ADC_OPTON);
            //            if (ADC_OPTON == ADC_OPT_MOTOR_VL || ADC_OPTON == ADC_OPT_MOTOR_VR) {
            //                if(MotorVoltageL > 1024){PIC16F1829_Blackout();}//OVER CURRENT
            //                if(MotorVoltageR > 1024){PIC16F1829_Blackout();}//OVER CURRENT
            //            }
            ADC_OPTON++;
            if (ADC_OPTON >= ADC_OPT_END) {
                ADC_OPTON = ADC_OPT_START + 1;
            }
            /////////////////////////////
            if (0 && BLACKOUT_MOTORS_IS_ON) {
                Cmd_Response('F');
            }
            LED_DEBUG = !LED_DEBUG;
        }
        /////////////////////////////
        if (RECEIVE_TIMEOUT > 10000ULL * 60) {//Meet every 60 Sec
            PIC16F1829_Blackout();
        }
        /////////////////////////////
        /*
        //The Formula
        //uint8_t VBattery =  (2.048/1024) * (4.2/(4.2 * 0.3125)) * VBT; //10/(10+22) = 0.3125
         */
        VBattery = (2.048f / 1024.0f) * (4.2f / (4.2f * 0.3125f)) * VBT; //10/(10+22) = 0.3125
        if (0 && VBattery < 3.3f) {
            LowBat = 1;
        }
        if (0 && LowBat == 1) {
            PIC16F1829_Blackout();
            Cmd_Response('L');
        }
        /////////////////////////////








    }
    /////////////////////////////
    while (1) {
        PIC16F1829_Blank_LED();
    }

    return;
}

void PIC16F1829_Blackout(void) {
    /////////////////////////////STOP MOTORS
    BLACKOUT_MOTORS_IS_ON = 1;
#ifdef P_CHANNEL_MOSFET_IS_USED
    //Duty cycle
    CCP1CONbits.DC1B = (uint8_t) (((PR2 + 1)* 4) & 0x03); //TMR2 IS USED to generate PWM
    CCPR1L = (uint8_t) ((((PR2 + 1)* 4) >> 2)& 0xFF); //TMR2 IS USED to generate PWM
    //Duty cycle
    CCP2CONbits.DC2B = (uint8_t) (((PR2 + 1)* 4) & 0x03); //TMR2 IS USED to generate PWM
    CCPR2L = (uint8_t) ((((PR2 + 1)* 4) >> 2)& 0xFF); //TMR2 IS USED to generate PWM
    ////CCP2CONbits.DC2B = (uint8_t) (((PR4 + 1)* 4) & 0x03);//TMR4 IS USED to generate PWM
    ////CCPR2L = (uint8_t) ((((PR4 + 1)* 4) >> 2)& 0xFF);//TMR4 IS USED to generate PWM
#elif N_CHANNEL_MOSFET_IS_USED
    CCPR1L = 0x00; //Duty cycle
    CCPR2L = 0x00; //Duty cycle
#endif
    /////////////////////////////STOP MOTORS

    return;
}

void PIC16F1829_Blank_LED(void) {
    //    PORTBbits.RB4 = 1;
    LED_DEBUG = 1;
    __delay_ms(1000);
    //    PORTBbits.RB4 = 0;
    LED_DEBUG = 0;
    __delay_ms(1000);
    return;
}

void PIC16F1829_InitUart(uint32_t baudrate) {
    /////////////////////////////UART
    APFCON0 = 0x00;
    APFCON1 = 0x00;
    INLVLB = 0xA0;
    //INLVLB = 0x00;
    TRISBbits.TRISB5 = 1;
    TRISBbits.TRISB7 = 0;
    ////////UART Disable
    RCSTAbits.SPEN = 0;
    __nop();
    ////////UART Enable Tx
    //9600 ->>    SPBRGH = 0x03;    SPBRGL = 0x40;
    SPBRGH = (uint8_t) (((FCY / baudrate / 4) - 1) >> 8);
    SPBRGL = (uint8_t) ((FCY / baudrate / 4) - 1);
    TXSTAbits.BRGH = 1; //High speed baud rate
    BAUDCONbits.BRG16 = 1; //16-bit Baud Rate Generator bit
    TXSTAbits.SYNC = 0; //Enable the asynchronous serial port
    RCSTAbits.SPEN = 1; //enable the EUSART
    TXSTAbits.TX9 = 0; //8bit
    BAUDCONbits.SCKP = 0; //inverted transmit is NOT desired
    TXSTAbits.TXEN = 1;
    //    PIE1bits.TXIE = 0x1;
    INTCONbits.GIE = 0x1;
    INTCONbits.PEIE = 0x1;
    ////////UART Enable Rx
    //9600 ->>    SPBRGH = 0x03;    SPBRGL = 0x40;
    SPBRGH = (uint8_t) (((FCY / baudrate / 4) - 1) >> 8);
    SPBRGL = (uint8_t) ((FCY / baudrate / 4) - 1);
    TXSTAbits.BRGH = 1; //High speed baud rate
    BAUDCONbits.BRG16 = 1; //16-bit Baud Rate Generator bit
    TXSTAbits.SYNC = 0; //Enable the asynchronous serial port
    RCSTAbits.SPEN = 1; //enable the EUSART
    PIE1bits.RCIE = 0x1;
    INTCONbits.GIE = 0x1;
    INTCONbits.PEIE = 0x1;
    RCSTAbits.RX9 = 0; //8bit
    RCSTAbits.CREN = 1; //

}

void PIC16F1829_Init(void) {
    /////////////////////////////OSC
    OSCCONbits.SCS = 0;
    OSCCONbits.IRCF = 0xE;
    OSCCONbits.SPLLEN = 1;


    OSCSTATbits.OSTS = 1;
    /////////////////////////////WDT
    WDTCONbits.SWDTEN = 1;
    WDTCONbits.WDTPS = 0x0C; //WDT time is based on 31 kHz LFINTOSC.
    /////////////////////////////LED
    ANSELB = 0x00;
    TRISBbits.TRISB4 = 0;
    /////////////////////////////UART
    PIC16F1829_InitUart(38400);

    /////////////////////////////FVR
    /*
        To ensure accurate temperature measurements, the
        user must wait at least 200 us after the ADC input
        multiplexer is connected to the temperature indicator
        output before the conversion is performed. In addition,
        the user must wait 200 us between sequential
        conversions of the temperature indicator output.
     */
    //Comparator and DAC Fixed Voltage Reference Peripheral output is 2 (2.048V)   ,,Fixed Voltage Reference output cannot exceed VDD.
    //ADC Fixed Voltage Reference Peripheral output is 2 (2.048V)                  ,,Fixed Voltage Reference output cannot exceed VDD.
    //Temperature Indicator Range Selection                                         ,,VOUT = VDD - 2VT (Low Range)
    FVRCON = 0x6A;
    //FVRCON = 0x6F;

    FVRCON |= 0x80; //Enable FVR
    //while(!FVRCONbits.FVRRDY);    //FVRRDY is always ‘1’ on devices with the LDO (PIC16F1825/9)


    /////////////////////////////ADC
    TRISCbits.TRISC0 = 1;
    TRISCbits.TRISC1 = 1;
    TRISCbits.TRISC2 = 1;
    ANSELCbits.ANSC0 = 1;
    ANSELCbits.ANSC1 = 1;
    ANSELCbits.ANSC2 = 1;
    //ADCCON1
    ADCON1bits.ADPREF = 0x3; //VREF+ is connected to internal Fixed Voltage Reference (FVR) module
    //ADCON1bits.ADPREF = 0x0; //VREF+ is connected to VDD
    ADCON1bits.ADNREF = 0x0; //VREF- is connected to VSS
    ADCON1bits.ADCS = 0x2; //FOSC/32
    ADCON1bits.ADFM = 1; //Right justified.
    //Interrupt
    //    PIR1bits.ADIF = 0;
    //    PIE1bits_t.ADIE = 1;
    //    INTCONbits_t.PEIE = 1;
    //    INTCONbits_t.GIE = 1;
    //A/D Clock/Internal RC Oscillator Period, 6 us > TAD > 2.5 us
    //Conversion Time 11 TAD
    //Acquisition Time 5 us
    ADCON0bits.CHS = 0x00;
    ADCON0bits.ADON = 1;
    __delay_us(10);
    ADCON0bits.ADGO = 1;
    /////////////////////////////PWM
    TRISCbits.TRISC3 = 1; //Disable the CCP2 pin output driver by setting the associated TRIS bit
    TRISCbits.TRISC5 = 1; //Disable the CCP1 pin output driver by setting the associated TRIS bit
    ANSELCbits.ANSC3 = 0;
    //Tpwm = (199+1) * 4 * (1/32Mhz) * 4 prescaler = 100us , 1/100us = 10KHz Fpwm
    //PWM Period = [(PRx) + 1] * 4 * TOSC * (TMRx Prescale Value)
    PR2 = 0xC7; //TMR2 IS USED to generate PWM
    ////PR4 = 0xC7;//TMR4 IS USED to generate PWM
    //َACTIVE HIGH
    CCP1CON = 0x0C; //Single PWM
    CCP2CON = 0x0C; //Single PWM
    //    //َACTIVE LOW
    //    CCP1CON = 0x0F; //Single PWM
    //    CCP2CON = 0x0F; //Single PWM

    CCP1AS = 0x00; //Auto-Shutdown off
    CCP2AS = 0x00; //Auto-Shutdown off
#ifdef P_CHANNEL_MOSFET_IS_USED
    //Duty cycle
    CCP1CONbits.DC1B = (uint8_t) (((PR2 + 1)* 4) & 0x03); //TMR2 IS USED to generate PWM
    CCPR1L = (uint8_t) ((((PR2 + 1)* 4) >> 2)& 0xFF); //TMR2 IS USED to generate PWM
    //Duty cycle
    CCP2CONbits.DC2B = (uint8_t) (((PR2 + 1)* 4) & 0x03); //TMR2 IS USED to generate PWM
    CCPR2L = (uint8_t) ((((PR2 + 1)* 4) >> 2)& 0xFF); //TMR2 IS USED to generate PWM
    ////CCP2CONbits.DC2B = (uint8_t) (((PR4 + 1)* 4) & 0x03);//TMR4 IS USED to generate PWM
    ////CCPR2L = (uint8_t) ((((PR4 + 1)* 4) >> 2)& 0xFF);//TMR4 IS USED to generate PWM
#elif N_CHANNEL_MOSFET_IS_USED
    CCPR1L = 0x00; //Duty cycle
    CCPR2L = 0x00; //Duty cycle
#endif
    CCPTMRSbits.C1TSEL = 0x0; //TMR2 IS USED to generate PWM
    CCPTMRSbits.C2TSEL = 0x0; //TMR2 IS USED to generate PWM
    //CCPTMRSbits.C2TSEL = 0x1; //TMR4 IS USED to generate PWM
    PWM1CON = 0x02; //PWM Delay Count
    PWM2CON = 0x02; //PWM Delay Count
    PSTR1CON = 0x01; //Enable PWM Signal just on P1A
    PSTR2CON = 0x01; //Enable PWM Signal just on P1C
    TMR2 = 0; //TMR2 IS USED to generate PWM
    ////TMR4 = 0;//TMR4 IS USED to generate PWM
    PIR1bits.TMR2IF = 0;
    ////PIR3bits.TMR4IF = 0;
    T2CONbits.T2CKPS = 0x1; //Pre scaler is 4
    ////T4CONbits.T4CKPS = 0x1; //Pre scaler is 4
    T2CONbits.TMR2ON = 1;
    ////T4CONbits.TMR4ON = 1;
    while (!PIR1bits.TMR2IF);
    ////while (!PIR3bits.TMR4IF);
    TRISCbits.TRISC3 = 0; //Enable the CCP2 pin output driver by Resetting the associated TRIS bit
    TRISCbits.TRISC5 = 0; //Enable the CCP1 pin output driver by Resetting the associated TRIS bit
    /////////////////////////////TMR
    PR4 = 0x32;
    TMR4 = 0;
    PIR3bits.TMR4IF = 0;
    T4CONbits.T4CKPS = 0x2; //Pre scaler is 16 to meet every 100u sec
    T4CONbits.TMR4ON = 1;
    PIE3bits.TMR4IE = 1;

    while (!PIR3bits.TMR4IF);

    return;
}

void PIC16F1829_ADC_Start(uint8_t option) {
    switch (option) {
        case ADC_OPT_VBT:
            ///////////////////////
            ADCON0bits.CHS = 0x04;
            __delay_us(10);
            ADCON0bits.ADGO = 1;
            while (ADCON0bits.ADGO);
            VBT = (uint16_t) ((ADRESH & 0xFFL) << 8) | (ADRESL & 0xFFL);
            break;
            ///////////////////////
        case ADC_OPT_MOTOR_VL:
            ///////////////////////
            ADCON0bits.CHS = 0x05;
            __delay_us(10);
            ADCON0bits.ADGO = 1;
            while (ADCON0bits.ADGO);
            MotorVoltageL = (uint16_t) ((ADRESH & 0xFFL) << 8) | (ADRESL & 0xFFL);
            break;
            ///////////////////////
        case ADC_OPT_MOTOR_VR:
            ///////////////////////
            ADCON0bits.CHS = 0x06;
            __delay_us(10);
            ADCON0bits.ADGO = 1;
            while (ADCON0bits.ADGO);
            MotorVoltageR = (uint16_t) ((ADRESH & 0xFFL) << 8) | (ADRESL & 0xFFL);
            break;
            ///////////////////////
        case ADC_OPT_TEMPERATURE:
            ///////////////////////
            ADCON0bits.CHS = 0x1D;
            __delay_us(200);
            ADCON0bits.ADGO = 1;
            while (ADCON0bits.ADGO);
            Temperature = (uint16_t) ((ADRESH & 0xFFL) << 8) | (ADRESL & 0xFFL);
            break;
            ///////////////////////
        case ADC_OPT_FVR:
            ///////////////////////
            ADCON0bits.CHS = 0x1F;
            __delay_us(10);
            ADCON0bits.ADGO = 1;
            while (ADCON0bits.ADGO);
            FVR = (uint16_t) ((ADRESH & 0xFFL) << 8) | (ADRESL & 0xFFL);
            break;
            ///////////////////////
    }
    return;
}

//__interrupt(high_priority) void _ADCInterrupt(void) {

//void __interrupt() ISR(void) {
//
//    LED_DEBUG = !LED_DEBUG;
//
//}

__interrupt() void isr(void) {
    if (PIR1bits.RCIF) {
        if (RCSTAbits.OERR) {
            RCSTAbits.CREN = 0;
            __nop();
            RCSTAbits.CREN = 1;
        }
        if (RCSTAbits.FERR) {
            RCSTAbits.SPEN = 0;
            __nop();
            RCSTAbits.SPEN = 1;
        }
        LOCK = 1;
        FIFO[FIFO_IDX_WRITE] = RCREG;
        if (FIFO[FIFO_IDX_WRITE] == 0xFA) {
            newPacketReceived = 1;
            RECEIVED_COUNT++;
            if (RECEIVED_COUNT == 0) {
                INVALID_RECEIVED_COUNT = 0;
            }
        }
        FIFO_IDX_WRITE++;
        if (FIFO_IDX_WRITE > FIFO_END) {
            memset((void*) FIFO, 0, FIFO_LEN); //TODO: WARNNING , Clearing FIFO may conflict with setting at the RC INTERRUPT
            FIFO_IDX_WRITE = 0;
        }
        LOCK = 0;

        if (strstr((void*) FIFO, "OK") != NULL) {
        
        }
        if (strstr((void*) FIFO, "+DISC:SUCCESS") != NULL) {
            //Disconnected
        }
        PIR1bits.RCIF = 0;
    }
    //////////////////////
    if (PIR1bits.TXIF) {
        PIR1bits.TXIF = 0;
    }
    //////////////////////
    if (PIR3bits.TMR4IF) {//Meet every 100uSec

        timeToReadReceivedBuf = 1;
        timeToClearWD++;
        //if (!BLACKOUT_MOTORS_IS_ON) {
        RECEIVE_TIMEOUT++;
        //}
        PIR3bits.TMR4IF = 0;
    }
    //////////////////////
    if (PIR1bits.ADIF) {
        PIR1bits.ADIF = 0;
    }
    //////////////////////
    return;
}

