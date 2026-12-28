
#ifndef _BT_HC05_H
#define	_BT_HC05_H

#include "def.h"

#define TRIS_BT_KEY          TRISBbits.TRISB6
#define BT_KEY               PORTBbits.RB6

#define TRIS_RST             TRISCbits.TRISC7
#define RST                  PORTCbits.RC7











void BT_HC05_Send(uint8_t * buf, uint16_t len);
void BT_HC05_SendChar(uint8_t buf) ;
void BT_HC05_Init(void);
void BT_HC05_Reset(void);
void BT_HC05_CommandMode(void);






#endif	/* PIC6F1829_H */

