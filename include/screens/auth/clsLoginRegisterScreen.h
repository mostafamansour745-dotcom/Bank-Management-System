#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsUser.h"

using namespace std;

class clsLoginRegisterScreen : protected clsScreen
{
private:
    static void PrintLoginRegisterRecordLine(clsUser::stLoginRegisterRecord LoginRegisterRecord);

public:
    static void ShowLoginRegisterScreen();
};
