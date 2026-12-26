#pragma once
#include <iostream>
using namespace std;
#include "C:\Users\ALfajr\source\repos\OPP Course 10\OPP Course 10\clsDate.h"
#include "clsUtil.h"
class clsInputValidateTemplate
{
public:
	template  <typename T> static bool IsNumberBetween(T Num, T From, T To)
	{
		if (Num >= From && Num <= To)
			return true;
		else
			return false;
	}
	template  <typename T> static bool IsDateBetween(T Date, T From, T To)
	 {
		 if ((T::IsDateAfterDate2(Date, From) || T::IsDateEqualDate2(Date, From))
			 && T::IsDateBeforeDate2(Date, To) || T::IsDateEqualDate2(Date, To))
		 {
			 return true;
		 }
		 if ((T::IsDateAfterDate2(Date, To) || T::IsDateEqualDate2(Date, To))
			 && T::IsDateBeforeDate2(Date, From) || T::IsDateEqualDate2(Date, From))
		 {
			 return true;
		 }


		 return false;
	 }
	 template  <typename T> static T ReadNumber(string ErrorMessage = "Invalid Number, Enter again")
	 {
		 T Number = 0;
		 while (!(cin >> Number))

		 {
			 cin.clear();
			 cin.ignore(std::numeric_limits < std::streamsize > ::max(),
				 '\n');
			 cout << ErrorMessage << endl;

		 };
		 return Number;
	 }
	 template  <typename T> static T ReadNumberBetween(T From, T To, string Message)
	 {
		 T Number = 0;
		 Number = ReadNumber();
		 while (!IsNumberBetween(Number, From, To))
		 {
			 cout << Message << endl;
			 Number = ReadIntNumber();
		 }
		 return Number;
	 }
	 template  <typename T> static T IsValideDate(T Date)
	 {
		 return T::IsValideDate(Date);
	 }

};

