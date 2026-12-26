#pragma once
#include <iostream>
#include "clsBankClient.h"
#include <iomanip>
#include <string>
#include "clsScreen.h"
using namespace std;
class clsTransferScreen :
    protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:\n";
        cout << "_______________________\n";
        cout << Client.FullName() << endl;
        cout << Client.AccountNumber() << endl;
        cout << Client.AccountBalance << endl;
        cout << "_______________________\n";
    }
    static string _ReadAccountNumber()
    {
        string AccountNumber = "";

        cout << "\nPlease Enter Account Number to Transfer From: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        return AccountNumber;
    }
    static double _ReadAmount(clsBankClient SourceClient)
    {
                double Amount = 0;
        cout << "\nPlease enter Transfer amount? ";
        Amount = clsInputValidate::ReadDblNumber();
        char Answer = 'n';
        while (Amount > SourceClient.AccountBalance)
        {
            cout << "Amount Exceeds the available balance, Enter anthor Amount? ";
            Amount = clsInputValidate::ReadDblNumber();
        }
        return Amount;
    }
public:
    static void ShowTransferScreen()
    {

        _DrawScreenHeader("\tTransfer Screen");
        

        clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumber());
        
        _PrintClient(SourceClient);

        clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumber());
        
        _PrintClient(DestinationClient);

        float Amount = _ReadAmount(SourceClient);


        cout << "\nAre you sure you want to perform this operation? y/n? ";
        char Answer = 'n';
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            if (SourceClient.Transfer(Amount, DestinationClient,CurrentUser.UserName))
            {

                
                cout << "\nTransfer done successfully\n";
            }
            else
            {
                cout << "\nTransfer Faild \n";
            }
        }

        _PrintClient(SourceClient);
        _PrintClient(DestinationClient);
    }
};

