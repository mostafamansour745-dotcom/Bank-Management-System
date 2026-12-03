#include <iostream>
#include <iomanip>
#include "screens/auth/clsLoginScreen.h"

using namespace std;

int main()
{
    while (true)
    {
        if (!clsLoginScreen::ShowLoginScreen())
        {
            break;
        }
    }

    return 0;
}
