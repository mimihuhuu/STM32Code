#ifndef __BH1750_H__
#define __BH1750_H__

#include "sys.h"

#define	  SlaveAddress   0x46   //定义器件在IIC总线中的从地址,根据ALT  ADDRESS地址引脚不同修改
                              //ALT  ADDRESS引脚接地时地址为0x46，接电源时地址为0xB8
/**************BH1750指令*************/
#define POWER_OFF         0x00    //断电
#define POWER_ON          0x01    //通电
#define MODULE_RESET      0x07    //重置
#define CONTINUE_H_MODE   0x10    //连续H分辨率模式->1(lx)分辨率
#define CONTINUE_H_MODE2  0x11    //连续H分辨率模式2->0.5(lx)分辨率
#define CONTINUE_L_MODE   0x13    //连续L分辨率模式->4(lx)分辨率
#define ONE_TIME_H_MODE   0x20    //一次H分辨率模式->1(lx)分辨率
#define ONE_TIME_H_MODE2  0x21    //一次H分辨率模式2->0.5(lx)分辨率
#define ONE_TIME_L_MODE   0x23    //一次L分辨率模式->4(lx)分辨率
//测量模式
#define Measure_Mode CONTINUE_H_MODE
//分辨率 光照强度(单位lx) = (High Byte + Low Byte)/1.2*测量精度
#if ((Measure_Mode==CONTINUE_H_MODE2)|(Measure_Mode==ONE_TIME_H_MODE2))
		#define resolurtion  0.5
#elif ((Measure_Mode==CONTINUE_H_MODE)|(Measure_Mode==ONE_TIME_H_MODE))
		#define resolurtion  1
#elif ((Measure_Mode==CONTINUE_L_MODE)|(Measure_Mode==ONE_TIME_L_MODE))
		#define resolurtion  4
#endif

#define BH1750_SCL_Clr() GPIO_ResetBits(GPIOB,GPIO_Pin_6)//SCL
#define BH1750_SCL_Set() GPIO_SetBits(GPIOB,GPIO_Pin_6)

#define BH1750_SDA_Clr() GPIO_ResetBits(GPIOB,GPIO_Pin_7)//SDA
#define BH1750_SDA_Set() GPIO_SetBits(GPIOB,GPIO_Pin_7)

#define BH1750_SDA_DATA() GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_7)

//IO方向设置
#define BH1750_SDA_IO_IN()  {GPIOB->CRL&=0X0FFFFFFF;GPIOB->CRL|=(u32)8<<28;}  //PB7
#define BH1750_SDA_IO_OUT() {GPIOB->CRL&=0X0FFFFFFF;GPIOB->CRL|=(u32)3<<28;}
//IO操作函数											   
#define BH1750_SDA_OUT PBout(7) //数据端口	PB7
#define	BH1750_SDA_IN  PBin(7)  //数据端口	PB7  
#define BH1750_SCL_OUT PBout(6)    

#define sda   GPIO_Pin_7
#define scl   GPIO_Pin_6
#define bh1750_PORT GPIOB	

void BH1750_Init(void);
//void  mread(void);         //连续的读取内部寄存器数据
//float read_BH1750(void);
uint8_t BH1750_Byte_Write(uint8_t data);
u16 BH1750_Read_Measure(void);
float BH1750_GetLight(void);

#endif

