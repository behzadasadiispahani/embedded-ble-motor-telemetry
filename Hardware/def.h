
#ifndef _DEF_H
#define	_DEF_H




#include <xc.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <errno.h>
#include <pic16f1829.h>



#include "PIC16F1829.h"
#include "BT_HC05.h"
#include "Commands.h"




#define LED_DEBUG                   PORTBbits.RB4

#define     PLLx                    8
#define     Fosc                    16000000 * PLLx
#define     FCY                     Fosc/4
#define     _XTAL_FREQ              FCY                 //      16000000 * 8 / 4  //32000000
//
//#define     PC_debug
//
//#define N_CHANNEL_MOSFET_IS_USED
#define P_CHANNEL_MOSFET_IS_USED

//////////////////////////////////////
#define ADC_OPT_START           0
#define ADC_OPT_VBT             1
#define ADC_OPT_MOTOR_VL        2
#define ADC_OPT_MOTOR_VR        3
#define ADC_OPT_TEMPERATURE     4
#define ADC_OPT_FVR             5
#define ADC_OPT_END             6
//////////////////////////////////////
#define FIFO_START_PACKET_OFFSET        2
#define FIFO_LEN                        68
#define FIFO_START                      0
#define FIFO_END                        FIFO_LEN - 1
#define FIFO_MAX_PACKET_SIZE            FIFO_END - 4

extern volatile uint16_t FIFO_IDX_WRITE;
extern volatile uint8_t FIFO[];
extern volatile uint8_t LOCK;
//////////////////////////////////////
extern volatile uint16_t VBT;
extern volatile uint16_t MotorVoltageL;
extern volatile uint16_t MotorVoltageR;
extern volatile uint16_t Temperature;
extern volatile uint16_t FVR;
//////////////////////////////////////
extern volatile uint64_t RECEIVED_COUNT;
extern volatile uint64_t INVALID_RECEIVED_COUNT;
//////////////////////////////////////




#endif	/* PIC6F1829_H */

