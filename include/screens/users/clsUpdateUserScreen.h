#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsUser.h"

using namespace std;

class clsUpdateUserScreen : protected clsScreen
{
private:
    static void _ReadUserInfo(clsUser& User);
    static void _PrintUser(clsUser User);
    static int _ReadPermissionsToSet();

public:
    static void ShowUpdateUserScreen();
};
