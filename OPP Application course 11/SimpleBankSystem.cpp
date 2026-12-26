

#include <iostream>
#include "clsLoginScreen.h"
using namespace std;



int main()
{
	//UserName : Admin & Password : 0000
	while(true)
	
	{
		
		if (!clsLoginScreen::ShowLoginScreen())
		{
			break;
		}
	}


	system("pause>0");
	return 0;
};


