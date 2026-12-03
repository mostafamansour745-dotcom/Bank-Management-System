#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsBankClient.h"

using namespace std;

class clsTotalBalancesScreen : protected clsScreen
{
private:
    static void PrintClientRecordBalanceLine(clsBankClient Client);

public:
    static void ShowTotalBalances();
};
