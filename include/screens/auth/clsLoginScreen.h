#pragma once

#include <iostream>
#include "screens/clsScreen.h"

using namespace std;

class clsLoginScreen : protected clsScreen
{
private:
    static bool _Login();
    void _Log();

public:
    static bool ShowLoginScreen();
};
