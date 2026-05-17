#ifndef __USART3_H
#define __USART3_H	 
#include "sys.h"  

void usart3_init(void);			//´®¿Ú3³õÊ¼»¯ 
void USART3_IRQHandler(void);
void Usart_SendString(USART_TypeDef *USARTx, unsigned char *str, unsigned short len);

#endif
