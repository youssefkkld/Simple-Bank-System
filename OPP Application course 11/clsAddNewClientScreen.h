#pragma once
#include <iostream>
#include "clsBankClient.h"
#include <iomanip>
#include "clsScreen.h"
using namespace std;
class clsAddNewClientScreen :protected clsScreen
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
	static  void ShowAddNewClientsScreen()
	{
		if (!CheckAccessRights(clsUser::enPermissions::pAddNewClient))
		{
			return;// this will exit the function and it will not continue
		}

		clsScreen::_DrawScreenHeader("\tAdd New Clients Screen");
		string AccountNumber = "";

		cout << "\nPlease Enter client Account Number: ";
		AccountNumber = clsInputValidate::ReadString();

		while (clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nAccount Number Is  Aleardy Used, choose another one: ";
			AccountNumber = clsInputValidate::ReadString();
		}
		clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);



		_ReadClientInfo(NewClient);
		clsBankClient::enSaveResults SaveResult;
		SaveResult = NewClient.Save();
		switch (SaveResult)
		{
		case  clsBankClient::enSaveResults::svSucceeded:
		{
			cout << "\nAccount Addeded Successfully :-)\n";
			_PrintClient(NewClient);
			break;
		}
		case clsBankClient::enSaveResults::svFaildEmptyObject:
		{
			cout << "\nError account was not saved because it's Empty";
			break;

		}
		case clsBankClient::enSaveResults::svFaildAccountNumberExists:
		{
			cout << "\nError account was not saved because account number is used!\n";
			break;

		}
		}
	}
};

