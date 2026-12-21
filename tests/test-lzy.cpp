#include "MenuStateMachine.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    BankApp app;
    app.run();
    return 0;
}
