#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsBankClient.h"

using namespace std;

class clsAddNewClientScreen : protected clsScreen
{
private:
    static void _ReadClientInfo(clsBankClient& Client);
    static void _PrintClient(clsBankClient Client);

public:
    static void ShowAddNewClientScreen();
};
