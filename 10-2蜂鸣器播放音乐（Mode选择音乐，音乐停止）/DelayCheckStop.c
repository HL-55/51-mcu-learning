
#include <REGX52.H>
#include "Delay.h"
sbit Buzzer=P2^5;

extern unsigned char Mode;
extern unsigned char MusicSelect;
void DelayCheckStop(unsigned int xms)
{
	unsigned int n;
	unsigned char k;
	static unsigned char Lastk;
	for(n=0;n<xms;n++)
	{
		Delay(1);
		k=0;
		if(P3_1==0){k=1;}
		else if(P3_0==0){k=2;}
		else if(P3_2==0){k=3;}
		else if(P3_3==0){k=4;}
		if(k!=0 && k!=Lastk)
		{
			Mode=k;
			if(k==4)
			{
				TR0=0;
				MusicSelect=0;
				Buzzer=0;
				return;
			}
		}
		Lastk=k;
	}
}