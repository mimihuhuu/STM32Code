#ifndef __DHT11_H
#define __DHT11_H

#include "sys.h"

//IO方向设置
#define DHT11_IO_IN()  {GPIOB->CRL&=0XFF0FFFFF;GPIOB->CRL|=(u32)8<<20;}
#define DHT11_IO_OUT() {GPIOB->CRL&=0XFF0FFFFF;GPIOB->CRL|=3<<20;}
//IO操作函数											   
#define	DHT11_DQ_OUT PBout(5) //数据端口	PB5
#define	DHT11_DQ_IN  PBin(5)  //数据端口	PB5


uint8_t DHT11_Init(void);//初始化DHT11
uint8_t DHT11_Read_Data(uint8_t *temp,uint8_t *humi); //读取温湿度
//uint8_t DHT11_Read_Data(uint8_t *tempH,uint8_t *tempL,uint8_t *humiH,uint8_t *humiL);  
uint8_t DHT11_Read_Byte(void);//读出一个字节
uint8_t DHT11_Read_Bit(void);//读出一个位
uint8_t DHT11_Check(void);//检测是否存在DHT11
void DHT11_Rst(void);//复位DHT11    
#endif



