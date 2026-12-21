#include "Bank.h"
#include "BankException.h"
#include "input.h"
#include "open.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

using std::cout;
using std::endl;

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    Bank bank('a');
    bank.addAccount(Account("10001", "张三", true, "pwd123", 50000, Date(2024, 2, 29), false));
    bank.addAccount(Account("10002", "李四", false, "123456", 120000, Date(2023, 8, 15), true));

    try
    {
        AccountService::queryAccount(bank);
        // AccountService::openAccount(bank);
        // AccountService::closeAccount(bank);
        AccountService::deposit(bank);
        // AccountService::withdraw(bank);

        cout << "\n当前账户列表:\n" << bank.accounts() << endl;
    }
    catch (const BankException& e)
    {
        cout << "异常: " << e.what() << endl;
    }
    return 0;
}
