#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsCurrency.h"

using namespace std;

class clsCurrenciesListScreen : protected clsScreen
{
private:
    static void PrintCurrencyRecordLine(clsCurrency Currency);

public:
    static void ShowCurrenciesListScreen();
};
