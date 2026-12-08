#include <REGX52.H>
#include "Delay.h"

#define MATRIX_LED_PORT P0
sbit RCK=P3^5;//RCLK
sbit SCK=P3^6;//SRCLK
sbit SER=P3^4;//SER
/**
  * @brief 74HC595写入一个字节
  * @param  要写入的字节
  * @retval 无
  */
void _74HC595_WriteByte(unsigned char Byte)
{
	unsigned char i;
	for(i=0;i<8;i++)
	{
		SER=Byte&(0x80>>i);
		SCK=1;
		SCK=0;
	}
//	SER=Byte&0x80;//将8位赋值一位时，只要不是0，那一位就置1；若Byte最高位是1则置一，是0则置0，不受其他位影响，并且只会有两种值，与前面赋值的逻辑刚好对应
//	SCK=1;
//	SCK=0;
//	SER=Byte&0x40;
//	SCK=1；
//	SCK=0;
//	SER=Byte&0x20;
//	SCK=1;
//	SCK=0;
//	SER=Byte&0x10;
//	SCK=1;
//	SCK=0;
//	SER=Byte&0x08;
//	SCK=1;
//	SCK=0;
//	SER=Byte&0x04;
//	SCK=1;
//	SCK=0;
//	SER=Byte&0x02;
//	SCK=1;
//	SCK=0;
//	SER=Byte&0x01;
//	SCK=1;
//	SCK=0;
	RCK=1;
	RCK=0;
}
/**
  * @brief LED点阵屏显示一列数据
  * @param Column：要选择的列，范围：0~7，0在最左边
  * @param Data：选择列显示的数据，高位在上，1为亮，0为灭
  * @retval 无
  */
void MatrixLED_ShowData(unsigned char Column,Data)
{
	_74HC595_WriteByte(Data);
	MATRIX_LED_PORT=~(0x80>>Column);
//	switch(Column)
//	{
//		case 7:P0_0=0;break;
//		case 6:P0_1=0;break;
//		case 5:P0_2=0;break;
//		case 4:P0_3=0;break;
//		case 3:P0_4=0;break;
//		case 2:P0_5=0;break;
//		case 1:P0_6=0;break;
	//		case 0:P0_7=0;break;//以0代表第一位是为了使移位的位数不用减一，主要是因为我不知道减一的写法		
//	}	
	Delay(1);//消
	MATRIX_LED_PORT=0xFF;// 影
}	
	
void main()
{
	SCK=0;
	RCK=0;
	while(1)
	{
		MatrixLED_ShowData(0,0x24);
		MatrixLED_ShowData(1,0x24);
		MatrixLED_ShowData(2,0xFF);
		MatrixLED_ShowData(3,0x24);
		MatrixLED_ShowData(4,0x24);
		MatrixLED_ShowData(5,0xFF);
		MatrixLED_ShowData(6,0x24);
		MatrixLED_ShowData(7,0x24);
	}	
}	
