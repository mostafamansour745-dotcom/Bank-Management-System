#include "screens/currency/clsCurrencyExchangeMainScreen.h"
#include <iomanip>
#include "utils/clsInputValidate.h"
#include "screens/currency/clsCurrenciesListScreen.h"
#include "screens/currency/clsFindCurrencyScreen.h"
#include "screens/currency/clsUpdateCurrencyRateScreen.h"
#include "screens/currency/clsCurrencyCalculatorScreen.h"

short clsCurrencyExchangeMainScreen::ReadCurrenciesMainMenueOptions()
{
    cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
    short Choice = clsInputValidate::ReadIntNumberBetween(1, 5, "Enter Number between 1 to 5? ");
    return Choice;
}

void clsCurrencyExchangeMainScreen::_GoBackToCurrenciesMenue()
{
    cout << "\n\nPress any key to go back to Currencies Menue...";
    system("pause > nul");
    ShowCurrenciesMenue();
}

void clsCurrencyExchangeMainScreen::_ShowCurrenciesListScreen()
{
    clsCurrenciesListScreen::ShowCurrenciesListScreen();
}

void clsCurrencyExchangeMainScreen::_ShowFindCurrencyScreen()
{
    clsFindCurrencyScreen::ShowFindCurrencyScreen();
}

void clsCurrencyExchangeMainScreen::_ShowUpdateCurrencyRateScreen()
{
    clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();
}

void clsCurrencyExchangeMainScreen::_ShowCurrencyCalculatorScreen()
{
    clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
}

void clsCurrencyExchangeMainScreen::_PerformCurrenciesMainMenueOptions(enCurrenciesMainMenueOptions CurrenciesMainMenueOptions)
{
    switch (CurrenciesMainMenueOptions)
    {
    case enCurrenciesMainMenueOptions::eListCurrencies:
    {
        system("cls");
        _ShowCurrenciesListScreen();
        _GoBackToCurrenciesMenue();
        break;
    }

    case enCurrenciesMainMenueOptions::eFindCurrency:
    {
        system("cls");
        _ShowFindCurrencyScreen();
        _GoBackToCurrenciesMenue();
        break;
    }

    case enCurrenciesMainMenueOptions::eUpdateCurrencyRate:
    {
        system("cls");
        _ShowUpdateCurrencyRateScreen();
        _GoBackToCurrenciesMenue();
        break;
    }

    case enCurrenciesMainMenueOptions::eCurrencyCalculator:
    {
        system("cls");
        _ShowCurrencyCalculatorScreen();
        _GoBackToCurrenciesMenue();
        break;
    }

    case enCurrenciesMainMenueOptions::eMainMenue:
    {
        // do nothing here the main screen will handle it :-) ;
    }
    }
}

void clsCurrencyExchangeMainScreen::ShowCurrenciesMenue()
{
    system("cls");
    _DrawScreenHeader("    Currency Exchange Main Screen");

    cout << setw(37) << left << "" << "===========================================\n";
    cout << setw(37) << left << "" << "\t\t  Currency Exchange Menue\n";
    cout << setw(37) << left << "" << "===========================================\n";
    cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
    cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
    cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
    cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
    cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
    cout << setw(37) << left << "" << "===========================================\n";

    _PerformCurrenciesMainMenueOptions((enCurrenciesMainMenueOptions)ReadCurrenciesMainMenueOptions());
}
