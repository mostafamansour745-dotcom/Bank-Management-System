#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsBankClient.h"

using namespace std;

class clsTransferScreen : protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client);
    static string _ReadAccountNumber();
    static float ReadAmount(clsBankClient SourceClient);

public:
    static void ShowTransferScreen();
};
