#pragma once
#include <iostream>
using namespace std;
#include "C:\Users\ALfajr\source\repos\OPP Course 10\OPP Course 10\clsDate.h"
#include "clsUtil.h"
class clsInputValidate
{

public:
	static bool IsNumberBetween(short Num, short From, short To)
	{
		if (Num >= From && Num <= To)
			return true;
		else
			return false;
	}
	static bool IsNumberBetween(int Num,int From,int To)
	{
		if (Num>= From && Num <= To)
			return true;
		else
			return false;
	}
	static bool IsNumberBetween(float Num, float From, float To)
	{
		if (Num >= From && Num <= To)
			return true;
		else
			return false;
	}
	static bool IsNumberBetween(double Num, double From, double To)
	{
		if (Num >= From && Num <= To)
			return true;
		else
			return false;
	}
	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
	{
		if ((clsDate::IsDateAfterDate2(Date, From) || clsDate::IsDateEqualDate2(Date, From))
			&& clsDate::IsDateBeforeDate2(Date,To) || clsDate::IsDateEqualDate2(Date, To))
		{
			return true;
		}
		if ((clsDate::IsDateAfterDate2(Date, To) || clsDate::IsDateEqualDate2(Date, To))
			&& clsDate::IsDateBeforeDate2(Date, From) || clsDate::IsDateEqualDate2(Date, From))
		{
			return true;
		}


		return false;
	}
	static int ReadIntNumber(string ErrorMessage="Invalid Number, Enter again")
	{
		int Number = 0;
		while (!(cin >> Number))

		{
			cin.clear();
			cin.ignore(std::numeric_limits < std::streamsize > ::max(),
				'\n');
			cout << ErrorMessage << endl;
			
		};
		return Number;
	}
	static double ReadDblNumber(string ErrorMessage = "Invalid Number, Enter again")
	{
		double Number = 0;
		while (!(cin >> Number))

		{
			cin.clear();
			cin.ignore(std::numeric_limits < std::streamsize > ::max(),
				'\n');
			cout << ErrorMessage << endl;

		};
		return Number;
	}
	static float ReadFloatNumber(string ErrorMessage = "Invalid Number, Enter again")
	{

		float Number = 0;
		while (!(cin >> Number))

		{
			cin.clear();
			cin.ignore(std::numeric_limits < std::streamsize > ::max(),
				'\n');
			cout << ErrorMessage << endl;

		};
		return Number;
	}

	static int ReadIntNumberBetween(int From,int To,string Message)
	{
		int Number = 0;
		Number = ReadIntNumber();
		while(!IsNumberBetween(Number, From, To))
		{
			cout << Message << endl;
			Number = ReadIntNumber();
		}
		return Number;
	}
	static short ReadShortNumberBetween(short From, short To, string Message)
	{
		short Number = 0;
		Number = ReadIntNumber();
		while (!IsNumberBetween(Number, From, To))
		{
			cout << Message << endl;
			Number = ReadIntNumber();
		}
		return Number;
	}
	static double ReadDblNumberBetween(double From, double To, string Message)
	{
		double Number = 0;
		Number = ReadIntNumber();
		while (!IsNumberBetween(Number, From, To))
		{
			cout << Message << endl;
			Number = ReadIntNumber();
		}
		return Number;
	}
	static bool IsValideDate(clsDate Date)
	{
		return clsDate::IsValideDate(Date);
	}
	static string ReadString()
	{
		string S1 = "";
		getline(cin >> ws, S1);
		return S1;
	}

};

