#include "core/clsCurrency.h"
#include <fstream>

clsCurrency clsCurrency::_ConvertLinetoCurrencyObject(string Line, string Seperator)
{
    vector<string> vCurrencyData;
    vCurrencyData = clsString::Split(Line, Seperator);

    if (vCurrencyData.size() < 4)
    {
        return _GetEmptyCurrencyObject();
    }

    return clsCurrency(enMode::UpdateMode, vCurrencyData[0], vCurrencyData[1], vCurrencyData[2],
        stod(vCurrencyData[3]));
}

string clsCurrency::_ConvertCurrencyObjectToLine(clsCurrency Currency, string Seperator)
{
    string stCurrencyRecord = "";
    stCurrencyRecord += Currency.Country() + Seperator;
    stCurrencyRecord += Currency.CurrencyCode() + Seperator;
    stCurrencyRecord += Currency.CurrencyName() + Seperator;
    stCurrencyRecord += to_string(Currency.Rate());

    return stCurrencyRecord;
}

vector<clsCurrency> clsCurrency::_LoadCurrencyDataFromFile()
{
    vector<clsCurrency> vCurrencys;

    fstream MyFile;
    MyFile.open("Currencies.txt", ios::in); // read Mode

    if (MyFile.is_open())
    {
        string Line;

        while (getline(MyFile, Line))
        {
            if (Line.empty())
                continue;

            clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
            if (!Currency.IsEmpty())
            {
                vCurrencys.push_back(Currency);
            }
        }

        MyFile.close();
    }

    return vCurrencys;
}

void clsCurrency::_SaveCurrencyDataToFile(vector<clsCurrency> vCurrencys)
{
    fstream MyFile;
    MyFile.open("Currencies.txt", ios::out); // overwrite

    string DataLine;

    if (MyFile.is_open())
    {
        for (clsCurrency C : vCurrencys)
        {
            DataLine = _ConvertCurrencyObjectToLine(C);
            MyFile << DataLine << endl;
        }

        MyFile.close();
    }
}

void clsCurrency::_Update()
{
    vector<clsCurrency> _vCurrencys;
    _vCurrencys = _LoadCurrencyDataFromFile();

    for (clsCurrency& C : _vCurrencys)
    {
        if (C.CurrencyCode() == CurrencyCode())
        {
            C = *this;
            break;
        }
    }

    _SaveCurrencyDataToFile(_vCurrencys);
}

clsCurrency clsCurrency::_GetEmptyCurrencyObject()
{
    return clsCurrency(enMode::EmptyMode, "", "", "", 0);
}

clsCurrency::clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
{
    _Mode = Mode;
    _Country = Country;
    _CurrencyCode = CurrencyCode;
    _CurrencyName = CurrencyName;
    _Rate = Rate;
}

vector<clsCurrency> clsCurrency::GetAllUSDRates()
{
    return _LoadCurrencyDataFromFile();
}

bool clsCurrency::IsEmpty()
{
    return (_Mode == enMode::EmptyMode);
}

string clsCurrency::Country()
{
    return _Country;
}

string clsCurrency::CurrencyCode()
{
    return _CurrencyCode;
}

string clsCurrency::CurrencyName()
{
    return _CurrencyName;
}

void clsCurrency::UpdateRate(float NewRate)
{
    _Rate = NewRate;
    _Update();
}

float clsCurrency::Rate()
{
    return _Rate;
}

clsCurrency clsCurrency::FindByCode(string CurrencyCode)
{
    CurrencyCode = clsString::UpperAllString(CurrencyCode);

    fstream MyFile;
    MyFile.open("Currencies.txt", ios::in); // read Mode

    if (MyFile.is_open())
    {
        string Line;
        while (getline(MyFile, Line))
        {
            clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
            if (Currency.CurrencyCode() == CurrencyCode)
            {
                MyFile.close();
                return Currency;
            }
        }

        MyFile.close();
    }

    return _GetEmptyCurrencyObject();
}

clsCurrency clsCurrency::FindByCountry(string Country)
{
    Country = clsString::UpperAllString(Country);

    fstream MyFile;
    MyFile.open("Currencies.txt", ios::in); // read Mode

    if (MyFile.is_open())
    {
        string Line;
        while (getline(MyFile, Line))
        {
            clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
            if (clsString::UpperAllString(Currency.Country()) == Country)
            {
                MyFile.close();
                return Currency;
            }
        }

        MyFile.close();
    }

    return _GetEmptyCurrencyObject();
}

bool clsCurrency::IsCurrencyExist(string CurrencyCode)
{
    clsCurrency C1 = clsCurrency::FindByCode(CurrencyCode);
    return (!C1.IsEmpty());
}

vector<clsCurrency> clsCurrency::GetCurrenciesList()
{
    return _LoadCurrencyDataFromFile();
}

float clsCurrency::ConvertToUSD(float Amount)
{
    if (Rate() == 0)
        return 0;

    return (float)(Amount / Rate());
}

float clsCurrency::ConvertToOtherCurrency(float Amount, clsCurrency Currency2)
{
    float AmountUSD = ConvertToUSD(Amount);
    if (Currency2.CurrencyCode() == "USD")
    {
        return AmountUSD;
    }
    return (float)AmountUSD * Currency2.Rate();
}
