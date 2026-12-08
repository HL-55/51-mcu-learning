#include <REGX52.H>
#include "Delay.h"
#include "Timer0.h"
#include "Key.h"
#include "DelayCheckStop.h"
//#define SPEED 400 //符号常量的应用，方便修改整体播放速度，而不是音调
#define P   0
#define L1  1
#define L1_ 2
#define L2  3
#define L2_ 4
#define L3  5
#define L4  6
#define L4_ 7
#define L5  8
#define L5_ 9
#define L6  10
#define L6_ 11
#define L7  12
#define M1  13
#define M1_ 14
#define M2  15
#define M2_ 16
#define M3  17
#define M4  18
#define M4_ 19
#define M5  20
#define M5_ 21
#define M6  22
#define M6_ 23
#define M7  24
#define H1  25
#define H1_ 26
#define H2  27
#define H2_ 28
#define H3  29
#define H4  30
#define H4_ 31
#define H5  32
#define H5_ 33
#define H6  34
#define H6_ 35
#define H7  36

sbit Buzzer=P2^5;
unsigned int code FreqTable[]={0,
						63628,63731,63835,63928,64021,64103,64185,64260,64331,64400,64463,64528,
						64580,64633,64684,64732,64777,64820,64860,64898,64934,64968,65000,65030,
						65058,65085,65110,65134,65157,65178,65198,65217,65235,65252,65268,65283};
unsigned char code Music1[]=  //只读：只能读不能写。具体表现为在此处定义好的数组Music[]中的值在后续无法更改。好处是存储容量大。
{
	P,16,P,16,P,16,
	M6,8,M7,8,H1,24,M7,8,H1,16,H3,16,M7,44,
	M3,16,M6,24,M5,8,M6,16,H1,16,M5,44,
	M3,16,M4,24,M3,8,M4,8,H1,24,M3,44,
	H1,16,M7,24,M4_,8,M4_,16,M7,16,M7,32,
	
	P,16,M6,8,M7,8,H1,24,M7,8,H1,16,H3,16,M7,44,
	M3,16,M6,24,M5,8,M6,16,H1,16,M5,44,
	M2,8,M3,8,M4,16,H1,8,M7,16,H1,16,H2,16,H3,8,H1,32,
	H1,8,M7,8,M6,16,M7,16,M5_,16,M6,40,
	
	H1,8,H2,8,H3,24,H2,8,H3,16,H5,16,H2,48,
	M5,16,H1,24,M7,8,H1,16,H3,16,H3,48,
	M6,8,M7,8,H1,16,M7,8,H1,8,H2,18,H1,24,M5,8,M5,32,
	H4,16,H3,16,H2,16,H1,16,H3,44,
	
	P,2,H3,16,H6,28,H5,28,H3,6,H2,6,H1,32,
	P,8,H1,8,H2,14,H1,8,H2,8,H2,16,H5,16,H3,44,
	P,2,H3,16,H6,28,H5,28,H3,6,H2,6,H1,32,
	P,6,H1,8,H2,20,H1,6,H2,14,M7,14,M6,44,
0xFF
};
unsigned char code Music2[]=  //只读：只能读不能写。具体表现为在此处定义好的数组Music[]中的值在后续无法更改。好处是存储容量大。
{
	P,16,
	M3,24,L7,6,M1,12,L7,24,
	M3,6,M5,12,M6,24,
	M1,2,M3,2,M6,2,H1,10,M7,6,M7,22,
	H1,2,H1,2,M7,2,M5,2,M2,2,M1,2,L7,2,L5_,2,
	L6,22,L7,6,M1,12,M2,24,M3,6,M5,12,M6,12,H4,12,
	P,5,H1,1,H1,1,H1,1,M7,1,M6,2,M3,2,M1,2,L6,2,L7,6,L7,2,M1,4,M1,2,M2,4,
0xFF
};
unsigned int SPEED1=300,SPEED2=400;
unsigned char FreqSelect=0,MusicSelect=0,Mode=0; 
void main()
{
	Timer0Init();
	while(1)
	{
		switch(Key())
		{
			case 1:Mode=1;break;
			case 2:Mode=2;break;
		 	case 4:Mode=4;TR0=0;MusicSelect=0;break;
		}
		if(Mode==1)
		{
			TR0=1;//使能循环播放
			if(Music1[MusicSelect]!=0xFF)
			{
				FreqSelect=Music1[MusicSelect];
				MusicSelect++;
				DelayCheckStop(SPEED1/8*Music1[MusicSelect]);
				if(Mode==4){TR0=0;MusicSelect=0;Buzzer=0;continue;}
				MusicSelect++;
				TR0=0;
				DelayCheckStop(20);
				if(Mode==4){TR0=0;MusicSelect=0;Buzzer=0;continue;}
				TR0=1;
			}
			else
			{
				MusicSelect=0;
				TR0=0;
			}
		}
		if(Mode==2)
		{
			TR0=1;
			if(Music2[MusicSelect]!=0xFF)
			{
				FreqSelect=Music2[MusicSelect];
				MusicSelect++;
				DelayCheckStop(SPEED2/8*Music2[MusicSelect]);
				if(Mode==4){TR0=0;MusicSelect=0;Buzzer=0;continue;}
				MusicSelect++;
				TR0=0;
				DelayCheckStop(5);
				if(Mode==4){TR0=0;MusicSelect=0;Buzzer=0;continue;}
				TR0=1;
			}
			else
			{
				MusicSelect=0;
				TR0=0;
			}
		}
	}
}
void Timer0_Routine() interrupt 1
{
//	if(Key()==4)//对音调的影响如何实现：是消抖的20ms还是本身判断占用的时间
//		{
//			TR0=0;
//			Mode=4;
//			MusicSelect=0;
//		}
	if(FreqTable[FreqSelect])
	{
	TL0 = FreqTable[FreqSelect]%256;
	TH0 = FreqTable[FreqSelect]/256;
	Buzzer=!Buzzer;
	}
}