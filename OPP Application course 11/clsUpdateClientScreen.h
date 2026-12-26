#pragma once
#include <iostream>
#include "clsBankClient.h"
#include <iomanip>
#include "clsScreen.h"
using namespace std;
class clsUpdateClientScreen :protected clsScreen
{
    static void _ReadClientInfo(clsBankClient& Client)
    {
        cout << "Enter FirstName :";
        Client.FirstName = clsInputValidate::ReadString();
        cout << "Enter LastName :";
        Client.LastName = clsInputValidate::ReadString();
        cout << "Enter Email :";
        Client.Email = clsInputValidate::ReadString();
        cout << "Enter Phone :";
        Client.Phone = clsInputValidate::ReadString();
        cout << "Enter PineCode :";
        Client.PinCode = clsInputValidate::ReadString();
        cout << "Enter Balance :";
        Client.AccountBalance = clsInputValidate::ReadFloatNumber();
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
    static void ShowUpdateClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pUpdateClients))
        {
            return;// this will exit the function and it will not continue
        }

        _DrawScreenHeader("\tUpdate Client Screen");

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

        cout << "\nAre you sure you want to update this client y/n? ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {

            cout << "\n\nUpdate Client Info:";
            cout << "\n____________________\n";


            _ReadClientInfo(Client1);

            clsBankClient::enSaveResults SaveResult;

            SaveResult = Client1.Save();

            switch (SaveResult)
            {
            case  clsBankClient::enSaveResults::svSucceeded:
            {
                cout << "\nAccount Updated Successfully :-)\n";

                _PrintClient(Client1);
                break;
            }
            case clsBankClient::enSaveResults::svFaildEmptyObject:
            {
                cout << "\nError account was not saved because it's Empty";
                break;

            }

            }

        }
    };

};