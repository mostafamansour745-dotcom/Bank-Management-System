#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsBankClient.h"

using namespace std;

class clsClientListScreen : protected clsScreen
{
private:
    static void PrintClientRecordLine(clsBankClient Client);

public:
    static void ShowClientsList();
};
