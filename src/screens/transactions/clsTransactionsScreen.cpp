#include "screens/transactions/clsTransactionsScreen.h"
#include <iomanip>
#include "utils/clsInputValidate.h"
#include "screens/transactions/clsDepositScreen.h"
#include "screens/transactions/clsWithdrawScreen.h"
#include "screens/transactions/clsTotalBalancesScreen.h"
#include "screens/transactions/clsTransferScreen.h"
#include "screens/transactions/clsTransferLogScreen.h"

short clsTransactionsScreen::ReadTransactionsMenueOption()
{
    cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
    short Choice = clsInputValidate::ReadIntNumberBetween(1, 6, "Enter Number between 1 to 6? ");
    return Choice;
}

void clsTransactionsScreen::_ShowDepositScreen()
{
    clsDepositScreen::ShowDepositScreen();
}

void clsTransactionsScreen::_ShowWithdrawScreen()
{
    clsWithdrawScreen::ShowWithdrawScreen();
}

void clsTransactionsScreen::_ShowTotalBalancesScreen()
{
    clsTotalBalancesScreen::ShowTotalBalances();
}

void clsTransactionsScreen::_ShowTransferScreen()
{
    clsTransferScreen::ShowTransferScreen();
}

void clsTransactionsScreen::_ShowTransferLog()
{
    clsTransferLogScreen::ShowTransferLogScreen();
}

void clsTransactionsScreen::_GoBackToTransactionsMenue()
{
    cout << "\n\nPress any key to go back to Transactions Menue...";
    system("pause > nul");
    ShowTransactionsMenue();
}

void clsTransactionsScreen::_PerformTransactionsMenueOption(enTransactionsMenueOptions TransactionsMenueOption)
{
    switch (TransactionsMenueOption)
    {
    case enTransactionsMenueOptions::eDeposit:
    {
        system("cls");
        _ShowDepositScreen();
        _GoBackToTransactionsMenue();
        break;
    }

    case enTransactionsMenueOptions::eWithdraw:
    {
        system("cls");
        _ShowWithdrawScreen();
        _GoBackToTransactionsMenue();
        break;
    }

    case enTransactionsMenueOptions::eShowTotalBalance:
    {
        system("cls");
        _ShowTotalBalancesScreen();
        _GoBackToTransactionsMenue();
        break;
    }
    case enTransactionsMenueOptions::eTransfer:
    {
        system("cls");
        _ShowTransferScreen();
        _GoBackToTransactionsMenue();
        break;
    }
    case enTransactionsMenueOptions::eTransferLog:
    {
        system("cls");
        _ShowTransferLog();
        _GoBackToTransactionsMenue();
        break;
    }

    case enTransactionsMenueOptions::eShowMainMenue:
    {
        // do nothing here the main screen will handle it :-) ;
    }
    }
}

void clsTransactionsScreen::ShowTransactionsMenue()
{
    if (!CheckAccessRights(clsUser::enPermissions::pTranactions))
    {
        return; // this will exit the function and it will not continue
    }

    system("cls");
    _DrawScreenHeader("\tTransactions Screen");

    cout << setw(37) << left << "" << "===========================================\n";
    cout << setw(37) << left << "" << "\t\t  Transactions Menue\n";
    cout << setw(37) << left << "" << "===========================================\n";
    cout << setw(37) << left << "" << "\t[1] Deposit.\n";
    cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
    cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
    cout << setw(37) << left << "" << "\t[4] Transfer Screen.\n";
    cout << setw(37) << left << "" << "\t[5] Transfer Log.\n";
    cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
    cout << setw(37) << left << "" << "===========================================\n";

    _PerformTransactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());
}
