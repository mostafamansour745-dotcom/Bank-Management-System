#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsBankClient.h"

using namespace std;

class clsFindClientScreen : protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client);

public:
    static void ShowFindClientScreen();
};
