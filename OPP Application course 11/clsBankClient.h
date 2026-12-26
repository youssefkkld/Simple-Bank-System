#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsPerson.h"
#include "clsUtil.h"
#include <fstream>

using namespace std;
class clsBankClient :public clsPerson
{
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
	enMode _Mode;
	string  _AccountNumber;
	string _PineCode;
	float _AccountBalance;
	bool _MarkedForDelete = false;


	static clsBankClient _ConvertLinetoRecord(string Line, string Seperator = "#//#")
	{
		vector<string> vClientData;

		vClientData = clsString::Split(Line, Seperator);
		return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3], vClientData[4], vClientData[5], stoi(vClientData[6]));

	}
	static string _ConvertRecordToLine(clsBankClient Client, string Seperator = "#//#")
	{

		string stClientRecord = "";
		stClientRecord += Client.FirstName + Seperator;
		stClientRecord += Client.LastName + Seperator;
		stClientRecord += Client.Email + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += Client.AccountNumber() + Seperator;
		stClientRecord += Client.PinCode + Seperator;
		stClientRecord += to_string(Client.AccountBalance);

		return stClientRecord;

	}

	static vector <clsBankClient> _LoadDataFromFile(string FileName)
	{

		vector <clsBankClient> vClients;

		fstream MyFile;
		MyFile.open(FileName, ios::in);

		if (MyFile.is_open())
		{

			string Line;


			while (getline(MyFile, Line))
			{

				clsBankClient Client = _ConvertLinetoRecord(Line);

				vClients.push_back(Client);
			}

			MyFile.close();

		}

		return vClients;

	}
	static void _SaveDataToFile(vector <clsBankClient> vClients)
	{

		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsBankClient C : vClients)
			{

				if (C.MarkedForDeleted() == false)
				{
					DataLine = _ConvertRecordToLine(C);
					MyFile << DataLine << endl;
				}


			}

			MyFile.close();

		}


	}
	void _Update()
	{
		vector <clsBankClient> vClients = _LoadDataFromFile("Clients.txt");

		for (clsBankClient& C : vClients)
		{
			if (C.AccountNumber() == _AccountNumber)
			{
				C = *this;
				break;
			}
		}
		_SaveDataToFile(vClients);
	}
	void _AddNew()
	{
		_AddDataLineToFile(_ConvertRecordToLine(*this));
	}
	void _AddDataLineToFile(string stDataLine)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);

		string DataLine;

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();

		}
	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
	struct stTrnsferLogRecord;

	static stTrnsferLogRecord _ConvertTransferLogLineToRecord(string Line, string Seperator = "#//#")
	{
		stTrnsferLogRecord TrnsferLogRecord;

		vector <string> vTrnsferLogRecordLine = clsString::Split(Line, Seperator);
		TrnsferLogRecord.DateTime = vTrnsferLogRecordLine[0];
		TrnsferLogRecord.SourceAccountNumber = vTrnsferLogRecordLine[1];
		TrnsferLogRecord.DestinationAccountNumber = vTrnsferLogRecordLine[2];
		TrnsferLogRecord.Amount = stod(vTrnsferLogRecordLine[3]);
		TrnsferLogRecord.srcBalanceAfter = stod(vTrnsferLogRecordLine[4]);
		TrnsferLogRecord.destBalanceAfter = stod(vTrnsferLogRecordLine[5]);
		TrnsferLogRecord.UserName = vTrnsferLogRecordLine[6];

		return TrnsferLogRecord;

	}


	string _PrepareTransferLogRecord(float Amount, clsBankClient DestinationClient,
		string UserName, string Seperator = "#//#")
	{
		string TransferLogRecord = "";
		TransferLogRecord += clsDate::GetSystemDateTimeString() + Seperator;
		TransferLogRecord += AccountNumber() + Seperator;
		TransferLogRecord += DestinationClient.AccountNumber() + Seperator;
		TransferLogRecord += to_string(Amount) + Seperator;
		TransferLogRecord += to_string(AccountBalance) + Seperator;
		TransferLogRecord += to_string(DestinationClient.AccountBalance) + Seperator;
		TransferLogRecord += UserName;
		return TransferLogRecord;
	}

	void _RegisterTransferLog(float Amount, clsBankClient DestinationClient, string UserName)
	{

		string stDataLine = _PrepareTransferLogRecord(Amount, DestinationClient, UserName);

		fstream MyFile;
		MyFile.open("TransfersLog.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

public:

	struct stTrnsferLogRecord
	{
		string DateTime;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		float Amount;
		float srcBalanceAfter;
		float destBalanceAfter;
		string UserName;

	};
	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PineCode, float AccountBalance)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PineCode = PineCode;
		_AccountBalance = AccountBalance;
	}
	string  AccountNumber()
	{
		return _AccountNumber;
	}
	bool MarkedForDeleted()
	{
		return _MarkedForDelete;
	}
	void SetPinCode(string PinCode)
	{
		_PineCode = PinCode;
	}
	string  GetPinCode()
	{
		return _PineCode;
	}
	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;
	void SetAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}
	float  GetAccountBalance()
	{
		return _AccountBalance;
	}
	__declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;
	//void Print()
	//{
	//    
	//    cout << "\nInfo: \n";
	//    cout << "\n_______________________\n";
	//    cout << "FirstName  : " <<FirstName << endl;
	//    cout << "LastName   : " << LastName << endl;
	//    cout << "FullName   : " << FullName() << endl;
	//    cout << "Email      :" << Email << endl;
	//    cout << "Phone      :" << Phone << endl;
	//    cout << "Acc.Number : " << _AccountNumber<< endl;
	//    cout << "Password   : " << _PineCode << endl;
	//    cout << "Balance    : " << _AccountBalance << endl;
	//    cout << "\n_______________________\n";
	//}
	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	static clsBankClient Find(string AccountNumber)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open())
		{

			string Line;


			while (getline(MyFile, Line))
			{

				clsBankClient Client = _ConvertLinetoRecord(Line);
				if (Client.AccountNumber() == AccountNumber)
				{
					MyFile.close();
					return Client;
				}
			}

			MyFile.close();
			return _GetEmptyClientObject();
		}
	}
	static clsBankClient Find(string AccountNumber, string PinCode)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open())
		{

			string Line;


			while (getline(MyFile, Line))
			{

				clsBankClient Client = _ConvertLinetoRecord(Line);
				if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
				{
					MyFile.close();
					return Client;
				}
			}

			MyFile.close();
			return _GetEmptyClientObject();
		}
	}
	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = Find(AccountNumber);
		return  !Client.IsEmpty();
	}
	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2 };
	enSaveResults Save()
	{
		switch (_Mode)
		{
		case clsBankClient::EmptyMode:
		{
			return enSaveResults::svFaildEmptyObject;
			break;
		}
		case clsBankClient::UpdateMode:
		{
			_Update();
			return enSaveResults::svSucceeded;
			break;
		}
		case clsBankClient::AddNewMode:
		{
			if (clsBankClient::IsClientExist(_AccountNumber))
			{
				return enSaveResults::svFaildAccountNumberExists;
			}
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResults::svSucceeded;

			}
			break;
		}

		};
	}
	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}
	bool Delete()
	{
		vector <clsBankClient> vClients = _LoadDataFromFile("Clients.txt");

		for (clsBankClient& C : vClients)
		{
			if (C.AccountNumber() == _AccountNumber)
			{
				C._MarkedForDelete = true;
				break;
			}
		}

		_SaveDataToFile(vClients);
		*this = _GetEmptyClientObject();
		return true;

	}
	static vector <clsBankClient> GetClientsList()
	{
		return _LoadDataFromFile("Clients.txt");
	}
	static double GetTotalBalances()
	{
		vector <clsBankClient> vClients = _LoadDataFromFile("Clients.txt");
		double TotalBalances = 0;
		for (clsBankClient& C : vClients)
		{
			TotalBalances += C.AccountBalance;
		}
		return TotalBalances;
	}
	void Deposit(double Amount)
	{
		_AccountBalance += Amount;
		Save();
	}
	bool Withdraw(double Amount)
	{
		if (Amount>_AccountBalance )
		{
			return false;
		}
		else
		{
			_AccountBalance -= Amount;
			Save();
			return true;
		}
	}
	bool Transfer(float Amount, clsBankClient& DestinationClient, string UserName)
	{
		if (Amount > AccountBalance)
		{
			return false;
		}
		Withdraw(Amount);
		DestinationClient.Deposit(Amount);
		_RegisterTransferLog(Amount, DestinationClient, UserName);
		return true;
	}
	static  vector <stTrnsferLogRecord> GetTransfersLogList()
	{

		vector <stTrnsferLogRecord> vRegisterTransferLogRecord;

		fstream MyFile;
		MyFile.open("TransfersLog.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;


			while (getline(MyFile, Line))
			{

				stTrnsferLogRecord RegisterTransferLogRecord = _ConvertTransferLogLineToRecord(Line);

				vRegisterTransferLogRecord.push_back(RegisterTransferLogRecord);
			}

			MyFile.close();

		}

		return vRegisterTransferLogRecord;

	}

};

