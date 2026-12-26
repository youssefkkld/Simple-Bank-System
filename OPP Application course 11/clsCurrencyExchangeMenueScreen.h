#pragma once
#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"
class clsCurrenciesMainMenueScreen:protected clsScreen
{
private:
	enum eCurrencyExchangeOption {eListCurrencies = 1,eFindCurrency=2,eUpdateCurrencyRate=3,eCurrencyCalculator=4,MainMenue=5};
	static void _ShowCurrenciesListScreen()
	{
		//cout << "\nList Currencies Screen Will be here...\n";
		clsCurrenciesListScreen::ShowTransferLogScreen();
		
	}
	static void _ShowFindCurrencyScreen()
	{
		 //cout << "\nFind Currency Screen Will be here...\n";
		clsFindCurrencyScreen::ShowFindCurrencyScreen();
	}
	static void _ShowUpdateCurrencyRateScreen()
	{
		// cout << "\nUpdate Rate Screen Will be here...\n";
		clsUpdateCurrencyRateScreen::ShowUpdateUserScreen();
	}
	static void _ShowCurrencyCalculatorScreen()
	{
		 //cout << "\nCurrency Calculator Screen Will be here...\n";
		clsCurrencyCalculatorScreen::ShowCurrencyCalculator();
		
	}
	static  void _GoBackToCurrencyExchange()
	{
		cout << setw(37) << left << "" << "\n\tPress any key to go back to Currency Exchange...\n";

		system("pause>0");
		ShowCurrencyExchange();
	}
	static short ReadCurrenciesMainMenueOptions()
	{
		cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 10, "Enter Number between 1 to 5? ");
		return Choice;
	}
	static void _PerfromCurrencyExchangeMainMenueOption(eCurrencyExchangeOption CurrencyExchangeOption)
	{ 
		switch (CurrencyExchangeOption)
		{
		case clsCurrenciesMainMenueScreen::eListCurrencies:
			system("cls");
			_ShowCurrenciesListScreen();
			_GoBackToCurrencyExchange();
			break;
		case clsCurrenciesMainMenueScreen::eFindCurrency:
			system("cls");
			_ShowFindCurrencyScreen();
			_GoBackToCurrencyExchange();
			break;
		case clsCurrenciesMainMenueScreen::eUpdateCurrencyRate:
			system("cls");
			_ShowUpdateCurrencyRateScreen();
			_GoBackToCurrencyExchange();
			break;
		case clsCurrenciesMainMenueScreen::eCurrencyCalculator:
			system("cls");
			_ShowCurrencyCalculatorScreen();
			_GoBackToCurrencyExchange();
			break;
		case clsCurrenciesMainMenueScreen::MainMenue:
			break;
		default:
			break;
		}
	}
public:
	static void ShowCurrencyExchange()
	{
		system("cls");
		_DrawScreenHeader("\t\tCurrency Exchange Main Screen");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
		cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
		cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
		cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
		cout << setw(37) << left << "" << "\t[5] Main Menue .\n";;
		cout << setw(37) << left << "" << "===========================================\n";

		_PerfromCurrencyExchangeMainMenueOption((eCurrencyExchangeOption)ReadCurrenciesMainMenueOptions());
	}
};

