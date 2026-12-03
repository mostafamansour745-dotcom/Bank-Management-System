#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsCurrency.h"

using namespace std;

class clsUpdateCurrencyRateScreen : protected clsScreen
{
private:
    static float _ReadRate();
    static void _PrintCurrency(clsCurrency Currency);

public:
    static void ShowUpdateCurrencyRateScreen();
};
