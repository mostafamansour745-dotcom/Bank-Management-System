#pragma once

#include <iostream>
#include "core/clsUser.h"
#include "core/Global.h"
#include "utils/clsDate.h"

using namespace std;

class clsScreen
{
protected:
    static void _DrawScreenHeader(string Title, string SubTitle = "");
    static bool CheckAccessRights(clsUser::enPermissions Permission);
};
