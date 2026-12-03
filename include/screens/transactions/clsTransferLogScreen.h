#pragma once

#include <iostream>
#include "screens/clsScreen.h"
#include "core/clsBankClient.h"

using namespace std;

class clsTransferLogScreen : protected clsScreen
{
private:
    static void PrintTransferLogRecordLine(clsBankClient::stTrnsferLogRecord TransferLogRecord);

public:
    static void ShowTransferLogScreen();
};
