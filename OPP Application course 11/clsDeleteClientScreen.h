#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;
class clsDeleteClientScreen:protected clsScreen
{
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
    static void ShowDeleteClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pDeleteClient))
        {
            return;// this will exit the function and it will not continue
        }
        clsScreen::_DrawScreenHeader("\tDelete Clients Screen");
        string AccountNumber = "";

        cout << "\nPlease Enter client Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);
        char Answer = 'n';
        cout << "\n\nAre you sure you want delete this client? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {

            if (Client1.Delete())
            {
                cout << "\nClient Deleted Successfully :-)\n";

                _PrintClient(Client1);
            }
            else
            {
                cout << "\nError Client Was not Deleted\n";
            }
        }
    }
};

