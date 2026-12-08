#include <REGX52.H>
#include "Delay.h"
#include "MatrixLED.h"

unsigned char code Animation[]={
0x00,0x00,0x00,0x00,0x20,0x50,0x38,0x28,0x38,0x26,0x41,0x81,0x82,0xA6,0x84,0x84,
0xA6,0x83,0x81,0xC3,0x44,0x34,0x14,0x38,0x50,0x30,0x00,0x00,0x00,0x00,0x00,0x00,
};
void main()
{
	unsigned char i,offset=0,Count=0;
	MatrixLED_Init();
	while(1)
	{
		for(i=0;i<8;i++)
		{	
			MatrixLED_ShowData(i,Animation[i+offset]);
		}
		Count++;
		if(Count>15)
		{
			Count=0;
			offset++;
			if(offset>23)//右移到尽头后左移
			{
				while(offset)
				{
					for(i=0;i<8;i++)
					{
					MatrixLED_ShowData(i,Animation[i+offset]);
					}
					Count++;
					if(Count>15)
					{
						Count=0;
						offset--;
					}
				}
			}			
		}
	}	
}	
