#pragma once
#include <iostream>
#include "clsBankClient.h"
#include <iomanip>
#include <string>
#include "clsScreen.h"
using namespace std;
class clsWithdrawScreen:protected clsScreen
{
    static string _ReadClientAccountNumber()
    {
        string AccountNumber = "";

        cout << "\nPlease enter AccountNumber? ";
        cin >> AccountNumber;
        return AccountNumber;

    }
    static void _PrintClient(clsBankClient Client)
    {

        cout << "\nInfo: \n";
        cout << "\n_______________________\n";
        cout << "FirstName  : " << Client.FirstName << endl;
        cout << "LastName   : " << Client.LastName << endl;
        cout << "FullName   : " << Client.FullName() << endl;
        cout << "Email      :" << Client.Email << endl;
        cout << "Phone      :" << Client.Phone << endl;
        cout << "Acc.Number : " << Client.AccountNumber() << endl;
        cout << "Password   : " << Client.PinCode << endl;
        cout << "Balance    : " << Client.AccountBalance << endl;
        cout << "\n_______________________\n";
    }

public:
    static void ShowWithdrawScreen()
    {
        _DrawScreenHeader("\tWithdraw Screen");

        string AccountNumber = _ReadClientAccountNumber();


        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
            AccountNumber = _ReadClientAccountNumber();
        }
        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);

        double Amount = 0;
        cout << "\nPlease enter Withdraw amount? ";
        Amount = clsInputValidate::ReadDblNumber();
        char Answer = 'n';


        cout << "\n\nAre you sure you want perfrom this transaction? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {

            if (Client1.Withdraw(Amount))
            {
                cout << "\nAmount Withdrew Successfully.\n";
                cout << "\nNew Balance Is: " << Client1.AccountBalance;
            }
            else
            {
                cout << "\nCannot withdraw, Insuffecient Balance!\n";
                cout << "\nAmout to withdraw is: " << Amount;
                cout << "\nYour Balance is: " << Client1.AccountBalance;

            }

        }
        else
        {
            cout << "\nOperation was cancelled.\n";
        }


    }
};

