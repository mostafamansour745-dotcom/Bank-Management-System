#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsUser.h"

using namespace std;

class clsDeleteUserScreen : protected clsScreen
{
private:
    static void _PrintUser(clsUser User);

public:
    static void ShowDeleteUserScreen();
};
