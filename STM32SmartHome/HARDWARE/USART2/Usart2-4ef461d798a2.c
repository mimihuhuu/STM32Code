//#include "usart2.h"	
///******************语音模块********************/
//uint8_t Usart2_RxPacket[10];	  //定义接收数据包数组
//uint8_t Usart2_RxFlag;					//定义接收数据包标志位
//uint8_t Usart2_seshig;					
//void Uart2_Init(void)
//{
//	GPIO_InitTypeDef GPIO_InitStructure;
//	USART_InitTypeDef USART_InitStructure;
//	NVIC_InitTypeDef NVIC_InitStructure;

//	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);	//使能Usart2，GPIOA时钟
//  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	//使能GPIOA时钟
//	
//	//Usart2_TX   GPIOA.2
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2; //PA2
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽输出
//	GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.2
//   
//    //Usart2_RX	  GPIOA.3初始化
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;//PA3
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
//	GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.3  

//  //Usart2 NVIC 配置
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
//  NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//抢占优先级
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;		//子优先级4
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
//	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器
//  
//  //USART 初始化设置
//	USART_InitStructure.USART_BaudRate = 9600;//串口波特率
//	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
//	USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
//	USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
//	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
//	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式

//	USART_Init(USART2, &USART_InitStructure); //初始化串口2
//	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);//开启串口接受中断
//	USART_Cmd(USART2, ENABLE);                    //使能串口2

//}

///**
//***********************************************************
//* @brief 对数据进行异或运算
//* @param data, 存储数组的首地址
//* @param len, 要计算的元素的个数
//* @return 异或运算结果
//***********************************************************
//*/
//uint8_t CalXorSum(const uint8_t *data, uint32_t len)
//{
//	uint8_t xorSum = 0;
//	for (uint32_t i = 0; i < len; i++)
//	{
//		xorSum ^= data[i];
//	}
//	return xorSum;
//} 


