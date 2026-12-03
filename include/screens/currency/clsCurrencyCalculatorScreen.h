#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsCurrency.h"

using namespace std;

class clsCurrencyCalculatorScreen : protected clsScreen
{
private:
    static float _ReadAmount();
    static clsCurrency _GetCurrency(string Message);
    static void _PrintCurrencyCard(clsCurrency Currency, string Title = "Currency Card:");
    static void _PrintCalculationsResults(float Amount, clsCurrency Currency1, clsCurrency Currency2);

public:
    static void ShowCurrencyCalculatorScreen();
};
