/**************************************************************************
 * 文件名  ：bh1750.c
 * 描述    ：光强传感模块     
****************************************************************************/
#include "BH1750.h"
#include "delay.h"

/***开始信号***/
void BH1750_IIC_Start()
{
  BH1750_SDA_Set();            //拉高数据线
  BH1750_SCL_Set();            //拉高时钟线
  delay_us(5);                 //延时
  BH1750_SDA_Clr();            //产生下降沿
  delay_us(5);                 //延时
  BH1750_SCL_Clr();            //拉低时钟线
	delay_us(5);                 //延时
}

/*****停止信号******/
void BH1750_IIC_Stop()
{
	BH1750_SDA_Clr();            //拉低数据线
	BH1750_SCL_Set();            //拉高时钟线
	delay_us(5);                 //延时
	BH1750_SDA_Set();            //产生上升沿
	delay_us(5);                 //延时
}

/**************************************
主机发送应答信号
入口参数:ack (0:ACK 1:NACK)
**************************************/
void BH1750_SendACK(int ack)
{
	if(ack == 1)          //写应答信号
		BH1750_SDA_Set(); 
	else if(ack == 0)
		BH1750_SDA_Clr(); 
	else
		return;
	delay_us(5);
  BH1750_SCL_Set();     //拉高时钟线
  delay_us(5);          //延时
  BH1750_SCL_Clr();     //拉低时钟线
  delay_us(5);          //延时
}
/*
void I2C_Ack(void)
{
	BH1750_SDA_Clr();
	delay_us(5);
	BH1750_SCL_Set();
	delay_us(5);
	BH1750_SCL_Clr();
	delay_us(5);
	BH1750_SDA_Set();
}
void I2C_NAck(void)
{
	BH1750_SDA_Set();
	delay_us(5);
	BH1750_SCL_Set();
	delay_us(5);
	BH1750_SCL_Clr();
	delay_us(5);
}*/

/**************************************
接收应答信号
**************************************/
uint8_t BH1750_RecvACK()
{
	uint8_t ret;
	BH1750_SDA_Set();
	delay_us(5);
  BH1750_SCL_Set();            //拉高时钟线
  delay_us(5);                 //延时	
	if(BH1750_SDA_DATA())        //读应答信号
    ret = 1 ;  
  else
    ret = 0 ;				
  BH1750_SCL_Clr();            //拉低时钟线
  delay_us(5);                 //延时
	return ret;
}

/**************************************
向IIC总线发送一个字节数据
**************************************/
void BH1750_SendByte(uint8_t dat)
{
  uint8_t i;
  for (i=0; i<8; i++)        //8位计数器
  {
		if( 0X80 & dat )         //发送数据时，从高位依次写入
      BH1750_SDA_Set();
    else
      BH1750_SDA_Clr();
		delay_us(5);
    BH1750_SCL_Set();        //拉高时钟线
    delay_us(5);             //延时
    BH1750_SCL_Clr();        //拉低时钟线
		dat <<= 1;
  }
}

/**************************************
IIC读取一个字节数据
**************************************/
uint8_t BH1750_RecvByte()
{
  uint8_t i;
  uint8_t dat = 0;
  BH1750_SDA_Set();          //使能内部上拉,准备读取数据,
  for (i=0; i<8; i++)         //8位计数器
  {
    dat <<= 1;
    BH1750_SCL_Set();               //拉高时钟线
    delay_us(5);             //延时			
		if(BH1750_SDA_DATA())
      dat=dat|0x01;  
		BH1750_SCL_Clr();                //拉低时钟线
    delay_us(5);            //延时
  }		
  return dat;
}

/**************************************
函数功能：BH1750写一个字节
输入参数：data:要写入的数据
返回值：  0:写入成功；1,2:写入失败
**************************************/
uint8_t BH1750_Byte_Write(uint8_t data)
{
	BH1750_IIC_Start();        //起始信号
	BH1750_SendByte(SlaveAddress|0);   //发送从机设备地址，0:写
	if(BH1750_RecvACK()==1)    //收到应答信号
		return 1;
	BH1750_SendByte(data);     //发送控制命令
	if(BH1750_RecvACK()==1)    //收到应答信号
		return 2;
	BH1750_IIC_Stop();         //发送停止信号
	return 0;
}

//初始化BH1750
void BH1750_Init()
{
  GPIO_InitTypeDef GPIO_InitStruct;

	RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitStruct.GPIO_Pin = sda | scl ;	
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;  
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(bh1750_PORT,&GPIO_InitStruct); 
	
	BH1750_Byte_Write(POWER_ON);
	BH1750_Byte_Write(MODULE_RESET);
	BH1750_Byte_Write(Measure_Mode);
	delay_ms(180);            //延时180ms
}
/*
//连续读出BH1750内部数据
void mread(void)
{   
	uchar i;	
  BH1750_Start();                          //起始信号
  BH1750_SendByte(SlaveAddress+1);         //发送设备地址+读信号
	
	for (i=0; i<3; i++)                      //连续读取6个地址数据，存储中BUF
  {
    BUF[i] = BH1750_RecvByte();          //BUF[0]存储0x32地址中的数据
    if (i == 3)
    {
      BH1750_SendACK(1);                //最后一个数据需要回NOACK
    }
    else
    {		
      BH1750_SendACK(0);                //回应ACK
    }
  }
  BH1750_Stop();                          //停止信号
  delay_ms(5);
}

float read_BH1750(void)
{
  int dis_data;                       //变量	
	float temp1;
	float temp2;
	Single_Write_BH1750(0x01);   // power on
  Single_Write_BH1750(0x10);   // H- resolution mode
  delay_ms(180);            //延时180ms
	mread();       //连续读出数据，存储在BUF中
  dis_data=BUF[0];
  dis_data=(dis_data<<8)+BUF[1]; //合成数据 
	temp1=dis_data/1.2;
	temp2=10*dis_data/1.2;	
	temp2=(int)temp2%10;
	OLED_ShowChar(87,16,'.',16,1); 
	OLED_ShowNum(94,16,temp2,3,16,1);	
	return temp1;
}
*/

u16 BH1750_Read_Measure(void)
{
	u16 recedata=0;
	BH1750_IIC_Start();         //起始信号
	BH1750_SendByte(SlaveAddress|0x01);         //发送设备地址+读信号
	if(BH1750_RecvACK()==1)
	{
		return 0;
	}
	recedata = BH1750_RecvByte();    //读取高八位
	BH1750_SendACK(0);     //主机应答
	recedata = (recedata << 8)+BH1750_RecvByte();    //读取低八位
	BH1750_SendACK(1);     //主机不应答
	BH1750_IIC_Stop();     //停止信号
	return recedata;
}

float BH1750_GetLight(void)
{ 
	return (float)(BH1750_Read_Measure()/1.2f*resolurtion);   //返回测量光照强度
}


