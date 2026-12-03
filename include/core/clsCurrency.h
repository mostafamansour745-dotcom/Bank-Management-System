#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "utils/clsString.h"

using namespace std;

class clsCurrency
{
private:
    enum enMode { EmptyMode = 0, UpdateMode = 1 };
    enMode _Mode;
    string _Country;
    string _CurrencyCode;
    string _CurrencyName;
    float _Rate;

    static clsCurrency _ConvertLinetoCurrencyObject(string Line, string Seperator = "#//#");
    static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#");
    static vector<clsCurrency> _LoadCurrencyDataFromFile();
    static void _SaveCurrencyDataToFile(vector<clsCurrency> vCurrencys);
    void _Update();
    static clsCurrency _GetEmptyCurrencyObject();

public:
    clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate);

    static vector<clsCurrency> GetAllUSDRates();
    bool IsEmpty();
    string Country();
    string CurrencyCode();
    string CurrencyName();
    void UpdateRate(float NewRate);
    float Rate();

    static clsCurrency FindByCode(string CurrencyCode);
    static clsCurrency FindByCountry(string Country);
    static bool IsCurrencyExist(string CurrencyCode);
    static vector<clsCurrency> GetCurrenciesList();

    float ConvertToUSD(float Amount);
    float ConvertToOtherCurrency(float Amount, clsCurrency Currency2);
};
