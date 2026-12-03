#include "core/clsBankClient.h"
#include "utils/clsDate.h"
#include <fstream>

clsBankClient clsBankClient::_ConvertLinetoClientObject(string Line, string Seperator)
{
    vector<string> vClientData;
    vClientData = clsString::Split(Line, Seperator);

    if (vClientData.size() < 7)
    {
        return _GetEmptyClientObject();
    }

    return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
        vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
}

string clsBankClient::_ConverClientObjectToLine(clsBankClient Client, string Seperator)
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

vector<clsBankClient> clsBankClient::_LoadClientsDataFromFile()
{
    vector<clsBankClient> vClients;

    fstream MyFile;
    MyFile.open("Clients.txt", ios::in); // read Mode

    if (MyFile.is_open())
    {
        string Line;

        while (getline(MyFile, Line))
        {
            if (Line.empty())
                continue;

            clsBankClient Client = _ConvertLinetoClientObject(Line);
            if (!Client.IsEmpty())
            {
                vClients.push_back(Client);
            }
        }

        MyFile.close();
    }

    return vClients;
}

void clsBankClient::_SaveCleintsDataToFile(vector<clsBankClient> vClients)
{
    fstream MyFile;
    MyFile.open("Clients.txt", ios::out); // overwrite

    string DataLine;

    if (MyFile.is_open())
    {
        for (clsBankClient C : vClients)
        {
            if (C.MarkedForDeleted() == false)
            {
                // we only write records that are not marked for delete.
                DataLine = _ConverClientObjectToLine(C);
                MyFile << DataLine << endl;
            }
        }

        MyFile.close();
    }
}

void clsBankClient::_Update()
{
    vector<clsBankClient> _vClients;
    _vClients = _LoadClientsDataFromFile();

    for (clsBankClient& C : _vClients)
    {
        if (C.AccountNumber() == AccountNumber())
        {
            C = *this;
            break;
        }
    }

    _SaveCleintsDataToFile(_vClients);
}

void clsBankClient::_AddNew()
{
    _AddDataLineToFile(_ConverClientObjectToLine(*this));
}

void clsBankClient::_AddDataLineToFile(string stDataLine)
{
    fstream MyFile;
    MyFile.open("Clients.txt", ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << stDataLine << endl;
        MyFile.close();
    }
}

clsBankClient clsBankClient::_GetEmptyClientObject()
{
    return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
}

clsBankClient::stTrnsferLogRecord clsBankClient::_ConvertTransferLogLineToRecord(string Line, string Seperator)
{
    stTrnsferLogRecord TrnsferLogRecord{};

    vector<string> vTrnsferLogRecordLine = clsString::Split(Line, Seperator);
    if (vTrnsferLogRecordLine.size() < 7)
    {
        return TrnsferLogRecord;
    }

    TrnsferLogRecord.DateTime = vTrnsferLogRecordLine[0];
    TrnsferLogRecord.SourceAccountNumber = vTrnsferLogRecordLine[1];
    TrnsferLogRecord.DestinationAccountNumber = vTrnsferLogRecordLine[2];
    TrnsferLogRecord.Amount = stod(vTrnsferLogRecordLine[3]);
    TrnsferLogRecord.srcBalanceAfter = stod(vTrnsferLogRecordLine[4]);
    TrnsferLogRecord.destBalanceAfter = stod(vTrnsferLogRecordLine[5]);
    TrnsferLogRecord.UserName = vTrnsferLogRecordLine[6];

    return TrnsferLogRecord;
}

string clsBankClient::_PrepareTransferLogRecord(float Amount, clsBankClient DestinationClient,
    string UserName, string Seperator)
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

void clsBankClient::_RegisterTransferLog(float Amount, clsBankClient DestinationClient, string UserName)
{
    string stDataLine = _PrepareTransferLogRecord(Amount, DestinationClient, UserName);

    fstream MyFile;
    MyFile.open("TransferLog.txt", ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << stDataLine << endl;
        MyFile.close();
    }
}

clsBankClient::clsBankClient(enMode Mode, string FirstName, string LastName,
    string Email, string Phone, string AccountNumber, string PinCode,
    float AccountBalance) :
    clsPerson(FirstName, LastName, Email, Phone)
{
    _Mode = Mode;
    _AccountNumber = AccountNumber;
    _PinCode = PinCode;
    _AccountBalance = AccountBalance;
}

bool clsBankClient::IsEmpty()
{
    return (_Mode == enMode::EmptyMode);
}

bool clsBankClient::MarkedForDeleted()
{
    return _MarkedForDelete;
}

string clsBankClient::AccountNumber()
{
    return _AccountNumber;
}

void clsBankClient::SetPinCode(string PinCode)
{
    _PinCode = PinCode;
}

string clsBankClient::GetPinCode()
{
    return _PinCode;
}

void clsBankClient::SetAccountBalance(float AccountBalance)
{
    _AccountBalance = AccountBalance;
}

float clsBankClient::GetAccountBalance()
{
    return _AccountBalance;
}

clsBankClient clsBankClient::Find(string AccountNumber)
{
    fstream MyFile;
    MyFile.open("Clients.txt", ios::in); // read Mode

    if (MyFile.is_open())
    {
        string Line;
        while (getline(MyFile, Line))
        {
            clsBankClient Client = _ConvertLinetoClientObject(Line);
            if (Client.AccountNumber() == AccountNumber)
            {
                MyFile.close();
                return Client;
            }
        }

        MyFile.close();
    }

    return _GetEmptyClientObject();
}

clsBankClient clsBankClient::Find(string AccountNumber, string PinCode)
{
    fstream MyFile;
    MyFile.open("Clients.txt", ios::in); // read Mode

    if (MyFile.is_open())
    {
        string Line;
        while (getline(MyFile, Line))
        {
            clsBankClient Client = _ConvertLinetoClientObject(Line);
            if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
            {
                MyFile.close();
                return Client;
            }
        }

        MyFile.close();
    }
    return _GetEmptyClientObject();
}

clsBankClient::enSaveResults clsBankClient::Save()
{
    switch (_Mode)
    {
    case enMode::EmptyMode:
    {
        if (IsEmpty())
        {
            return enSaveResults::svFaildEmptyObject;
        }
    }

    case enMode::UpdateMode:
    {
        _Update();
        return enSaveResults::svSucceeded;
        break;
    }

    case enMode::AddNewMode:
    {
        // This will add new record to file or database
        if (clsBankClient::IsClientExist(_AccountNumber))
        {
            return enSaveResults::svFaildAccountNumberExists;
        }
        else
        {
            _AddNew();
            // We need to set the mode to update after add new
            _Mode = enMode::UpdateMode;
            return enSaveResults::svSucceeded;
        }

        break;
    }
    }

    return enSaveResults::svFaildEmptyObject;
}

bool clsBankClient::IsClientExist(string AccountNumber)
{
    clsBankClient Client1 = clsBankClient::Find(AccountNumber);
    return (!Client1.IsEmpty());
}

bool clsBankClient::Delete()
{
    vector<clsBankClient> _vClients;
    _vClients = _LoadClientsDataFromFile();

    for (clsBankClient& C : _vClients)
    {
        if (C.AccountNumber() == _AccountNumber)
        {
            C._MarkedForDelete = true;
            break;
        }
    }

    _SaveCleintsDataToFile(_vClients);

    *this = _GetEmptyClientObject();

    return true;
}

clsBankClient clsBankClient::GetAddNewClientObject(string AccountNumber)
{
    return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
}

vector<clsBankClient> clsBankClient::GetClientsList()
{
    return _LoadClientsDataFromFile();
}

void clsBankClient::Deposit(double Amount)
{
    _AccountBalance += Amount;
    Save();
}

bool clsBankClient::Withdraw(double Amount)
{
    if (Amount > _AccountBalance)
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

double clsBankClient::GetTotalBalances()
{
    vector<clsBankClient> vClients = clsBankClient::GetClientsList();

    double TotalBalances = 0;

    for (clsBankClient Client : vClients)
    {
        TotalBalances += Client.AccountBalance;
    }

    return TotalBalances;
}

bool clsBankClient::Transfer(float Amount, clsBankClient& DestinationClient, string UserName)
{
    if (AccountNumber() == DestinationClient.AccountNumber() || Amount <= 0 || Amount > AccountBalance)
    {
        return false;
    }

    Withdraw(Amount);
    DestinationClient.Deposit(Amount);
    _RegisterTransferLog(Amount, DestinationClient, UserName);

    return true;
}

vector<clsBankClient::stTrnsferLogRecord> clsBankClient::GetTransfersLogList()
{
    vector<stTrnsferLogRecord> vTransferLogRecord;

    fstream MyFile;
    MyFile.open("TransferLog.txt", ios::in); // read Mode

    if (MyFile.is_open())
    {
        string Line;
        stTrnsferLogRecord TransferRecord;

        while (getline(MyFile, Line))
        {
            if (Line.empty())
                continue;

            TransferRecord = _ConvertTransferLogLineToRecord(Line);
            if (!TransferRecord.DateTime.empty())
            {
                vTransferLogRecord.push_back(TransferRecord);
            }
        }

        MyFile.close();
    }

    return vTransferLogRecord;
}
