#pragma once

#include <iostream>
#include "screens/clsScreen.h"

using namespace std;

class clsTransactionsScreen : protected clsScreen
{
private:
    enum enTransactionsMenueOptions {
        eDeposit = 1, eWithdraw = 2,
        eShowTotalBalance = 3, eTransfer = 4,
        eTransferLog = 5, eShowMainMenue = 6
    };

    static short ReadTransactionsMenueOption();
    static void _ShowDepositScreen();
    static void _ShowWithdrawScreen();
    static void _ShowTotalBalancesScreen();
    static void _ShowTransferScreen();
    static void _ShowTransferLog();
    static void _GoBackToTransactionsMenue();
    static void _PerformTransactionsMenueOption(enTransactionsMenueOptions TransactionsMenueOption);

public:
    static void ShowTransactionsMenue();
};
