#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "core/clsPerson.h"
#include "utils/clsString.h"

using namespace std;

class clsBankClient : public clsPerson
{
public:
    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };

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

    enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2 };

private:
    enMode _Mode;

    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    bool _MarkedForDelete = false;

    static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#");
    static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#");
    static vector<clsBankClient> _LoadClientsDataFromFile();
    static void _SaveCleintsDataToFile(vector<clsBankClient> vClients);
    void _Update();
    void _AddNew();
    void _AddDataLineToFile(string stDataLine);
    static clsBankClient _GetEmptyClientObject();
    static stTrnsferLogRecord _ConvertTransferLogLineToRecord(string Line, string Seperator = "#//#");
    string _PrepareTransferLogRecord(float Amount, clsBankClient DestinationClient,
        string UserName, string Seperator = "#//#");
    void _RegisterTransferLog(float Amount, clsBankClient DestinationClient, string UserName);

public:
    clsBankClient(enMode Mode, string FirstName, string LastName,
        string Email, string Phone, string AccountNumber, string PinCode,
        float AccountBalance);

    bool IsEmpty();
    bool MarkedForDeleted();

    string AccountNumber();

    void SetPinCode(string PinCode);
    string GetPinCode();
    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

    void SetAccountBalance(float AccountBalance);
    float GetAccountBalance();
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

    static clsBankClient Find(string AccountNumber);
    static clsBankClient Find(string AccountNumber, string PinCode);

    enSaveResults Save();

    static bool IsClientExist(string AccountNumber);
    bool Delete();
    static clsBankClient GetAddNewClientObject(string AccountNumber);
    static vector<clsBankClient> GetClientsList();

    void Deposit(double Amount);
    bool Withdraw(double Amount);
    static double GetTotalBalances();

    bool Transfer(float Amount, clsBankClient& DestinationClient, string UserName);
    static vector<stTrnsferLogRecord> GetTransfersLogList();
};
