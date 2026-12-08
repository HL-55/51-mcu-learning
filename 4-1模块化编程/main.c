#include <REGX52.H>
#include "Delay.h"
#include "Nixie.h"

void main()
{

	while(1)
	{
		Nixie(1,7);
		Nixie(2,2);
		Nixie(3,7);
		Nixie(4,7);
		Nixie(5,1);
		Nixie(6,9);
	}
	
	
}