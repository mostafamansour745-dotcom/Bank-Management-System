#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "core/clsPerson.h"
#include "utils/clsString.h"
#include "utils/clsDate.h"
#include "utils/clsUtil.h"

using namespace std;

class clsUser : public clsPerson
{
public:
    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };

    enum enPermissions {
        eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
        pUpdateClients = 8, pFindClient = 16, pTranactions = 32, pManageUsers = 64,
        pShowLogInRegister = 128
    };

    struct stLoginRegisterRecord
    {
        string DateTime;
        string UserName;
        string Password;
        int Permissions;
    };

    enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2 };

private:
    enMode _Mode;
    string _UserName;
    string _Password;
    string _EncryptedPassword;
    int _Permissions;

    bool _MarkedForDelete = false;

    static stLoginRegisterRecord _ConvertLoginRegisterLineToRecord(string Line, string Seperator = "#//#");
    string _PrepareLogInRecord(string Seperator = "#//#");
    static clsUser _ConvertLinetoUserObject(string Line, string Seperator = "#//#");
    static string _ConverUserObjectToLine(clsUser User, string Seperator = "#//#");
    static vector<clsUser> _LoadUsersDataFromFile();
    static void _SaveUsersDataToFile(vector<clsUser> vUsers);
    void _Update();
    void _AddNew();
    void _AddDataLineToFile(string stDataLine);
    static clsUser _GetEmptyUserObject();
    static string EnctyptedPassword(string Password);

public:
    clsUser(enMode Mode, string FirstName, string LastName,
        string Email, string Phone, string UserName, string Password,
        int Permissions);

    bool IsEmpty();
    bool MarkedForDeleted();

    string GetUserName();
    void SetUserName(string UserName);
    __declspec(property(get = GetUserName, put = SetUserName)) string UserName;

    void SetPassword(string Password);
    string GetPassword();
    __declspec(property(get = GetPassword, put = SetPassword)) string Password;

    void SetPermissions(int Permissions);
    int GetPermissions();
    __declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

    static clsUser Find(string UserName);
    static clsUser Find(string UserName, string Password);

    enSaveResults Save();

    static bool IsUserExist(string UserName);
    bool Delete();
    static clsUser GetAddNewUserObject(string UserName);
    static vector<clsUser> GetUsersList();

    bool CheckAccessPermission(enPermissions Permission);
    void RegisterLogIn();
    static vector<stLoginRegisterRecord> GetLoginRegisterList();
};
