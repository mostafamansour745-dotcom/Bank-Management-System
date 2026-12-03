#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsBankClient.h"

using namespace std;

class clsUpdateClientScreen : protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client);
    static void ReadClientInfo(clsBankClient& Client);

public:
    static void ShowUpdateClientScreen();
};
