#include "utils/clsInputValidate.h"
#include <limits>

bool clsInputValidate::IsNumberBetween(short Number, short From, short To)
{
    if (Number >= From && Number <= To)
        return true;
    else
        return false;
}

bool clsInputValidate::IsNumberBetween(int Number, int From, int To)
{
    if (Number >= From && Number <= To)
        return true;
    else
        return false;
}

bool clsInputValidate::IsNumberBetween(double Number, double From, double To)
{
    if (Number >= From && Number <= To)
        return true;
    else
        return false;
}

bool clsInputValidate::IsDateBetween(clsDate Date, clsDate From, clsDate To)
{
    // Date>=From && Date<=To
    if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
        &&
        (clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To)))
    {
        return true;
    }

    // Date>=To && Date<=From
    if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
        &&
        (clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From)))
    {
        return true;
    }

    return false;
}

int clsInputValidate::ReadIntNumber(string ErrorMessage)
{
    int Number = 0;
    while (!(cin >> Number))
    {
        if (cin.eof())
            return 0;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << ErrorMessage;
    }
    return Number;
}

int clsInputValidate::ReadIntNumberBetween(int From, int To, string ErrorMessage)
{
    int Number = ReadIntNumber();

    while (!IsNumberBetween(Number, From, To))
    {
        cout << ErrorMessage;
        Number = ReadIntNumber();
    }
    return Number;
}

double clsInputValidate::ReadFloatNumber(string ErrorMessage)
{
    float Number = 0;
    while (!(cin >> Number))
    {
        if (cin.eof())
            return 0;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << ErrorMessage;
    }
    return Number;
}

double clsInputValidate::ReadFloatNumberBetween(double From, double To, string ErrorMessage)
{
    float Number = ReadFloatNumber();

    while (!IsNumberBetween(Number, From, To))
    {
        cout << ErrorMessage;
        Number = ReadDblNumber();
    }
    return Number;
}

double clsInputValidate::ReadDblNumber(string ErrorMessage)
{
    double Number = 0;
    while (!(cin >> Number))
    {
        if (cin.eof())
            return 0;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << ErrorMessage;
    }
    return Number;
}

double clsInputValidate::ReadDblNumberBetween(double From, double To, string ErrorMessage)
{
    double Number = ReadDblNumber();

    while (!IsNumberBetween(Number, From, To))
    {
        cout << ErrorMessage;
        Number = ReadDblNumber();
    }
    return Number;
}

bool clsInputValidate::IsValideDate(clsDate Date)
{
    return clsDate::IsValidDate(Date);
}

string clsInputValidate::ReadString()
{
    string S1 = "";
    // Usage of std::ws will extract allthe whitespace character
    getline(cin >> ws, S1);
    return S1;
}
