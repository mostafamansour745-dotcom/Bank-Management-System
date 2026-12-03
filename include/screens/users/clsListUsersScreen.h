#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsUser.h"

using namespace std;

class clsListUsersScreen : protected clsScreen
{
private:
    static void _PrintUserRecordLine(clsUser User);

public:
    static void ShowUsersList();
};
