#include <REGX52.H>
#include "Timer0.h"
#include "Key.h"
#include <INTRINS.H>

unsigned char KeyNum,LEDMode;


void main()
{
	P2=0xFE;
	Timer0Init();
	while(1)
	{
		KeyNum=Key();
		if(KeyNum)
		{
			if(KeyNum==1)
			{
				LEDMode++;
				if(LEDMode>=2)LEDMode=0;		
			}	
		}		
	}
}

void Timer0_Routine() interrupt 1
{
	static unsigned int T0Count=0;//静态变量，可以防止该函数运行完后将变量的初始值销毁，和全局变量是一个效果
	TL0 = 0x18;		
	TH0 = 0xFC;
	T0Count++;
	if(T0Count>=300)
	{
		T0Count=0;
		if(LEDMode==0){P2=_crol_(P2,1);}
		if(LEDMode==1){P2=_cror_(P2,1);}
	}
}

/*定时器中断函数模板
void Timer0_Routine() interrupt 1
{
	static unsigned int T0Count=0;
	TL0 = 0x18;		
	TH0 = 0xFC;
	T0Count++;
	if(T0Count>=300)
	{
		T0Count=0;
	}
}
*/