#pragma once
#include <iostream>
#include "clsCurrency.h"
#include <iomanip>
#include <string>
#include "clsInputValidate.h"
#include "clsScreen.h"
class clsCurrencyCalculatorScreen :
    protected clsScreen
{
private:
    static clsCurrency _GetCurrency(string Message)
    {
        string CurrencyCode = "";

        cout << Message<<endl;
        CurrencyCode = clsInputValidate::ReadString();

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\nCurrencyCode is not found, choose another one: ";
            CurrencyCode = clsInputValidate::ReadString();
        }
        clsCurrency Currency = Currency.FindByCode(CurrencyCode);
        return Currency;
    }
    static double _ReadAmount()
    {
        double Amount = 0;
        cout << "\nEnter amount to Exchange ? ";
        Amount = clsInputValidate::ReadDblNumber();
        return Amount;
    }
    static void _PrintCurrencyCard(clsCurrency Currency,string Tittle = "Currency Card")
    {
        cout << "\n" << Tittle << "\n";        
        cout << "\n___________________";
        cout << "\nCountry : " << Currency.Country();
        cout << "\nCode    : " << Currency.CurrencyCode();
        cout << "\nName    : " << Currency.CurrencyName();
        cout << "\nRate(1$): " << Currency.Rate();
        cout << "\n___________________\n";

    }
    static void _PrintCalculationsResults(float Amount, clsCurrency Currency1, clsCurrency Currency2)
    {
        _PrintCurrencyCard(Currency1, "Convert From:");
        float AmountInUSD = Currency1.ConvertToUSD(Amount);
        cout << Amount << " " << Currency1.CurrencyCode() << " = " << AmountInUSD << " USD\n";
        if (Currency2.CurrencyCode() == "USD")
        {
            return ;
        }
        cout << "\nConverting from USD to:\n";
        _PrintCurrencyCard(Currency2, "To:");
        float AmountInCurrrency2 = Currency1.ConvertToOtherCurrency(Amount, Currency2);

        cout << Amount << " " << Currency1.CurrencyCode()
            << " = " << AmountInCurrrency2 << " " << Currency2.CurrencyCode();
    }
public:
    static void ShowCurrencyCalculator()
    {
        char Continue = 'y';
        while(Continue=='Y',Continue=='y')
        {
            system("cls");
            _DrawScreenHeader("\tCurrecny Calculator Screen");
            clsCurrency Currency1 = _GetCurrency("Please Enter Currency1 Code:");
            clsCurrency Currency2 = _GetCurrency("Please Enter Currency2 Code:");
            float Amount = _ReadAmount();

            _PrintCalculationsResults(Amount, Currency1, Currency2);
            cout << "\n\nDo you want to perform another calculation? y/n ?";
            cin >> Continue;
          
        } 
    }
};

