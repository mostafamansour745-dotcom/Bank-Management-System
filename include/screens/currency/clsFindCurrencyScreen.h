#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsCurrency.h"

using namespace std;

class clsFindCurrencyScreen : protected clsScreen
{
private:
    static void _PrintCurrency(clsCurrency Currency);
    static void _ShowResult(clsCurrency Currency);

public:
    static void ShowFindCurrencyScreen();
};
