#include "Account.h"
#include "Bank.h"
#include "BankException.h"
#include "BankLinkedList.h"
#include "Date.h"
#include "RecorrectKey.h"
#include "Sort.h"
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
    bank.addAccount(Account("1003", "王芳", false, "pwd3", 30000, Date(2022, 3, 15), false));
    bank.addAccount(Account("1001", "陈思", false, "pwd1", 80000, Date(2023, 5, 20), true));
    bank.addAccount(Account("1002", "小灰灰", true, "pwd2", 50000, Date(2020, 7, 1), true));
    bank.addAccount(Account("1005", "张三", true, "pwd5", 60000, Date(2021, 1, 10), false));
    bank.addAccount(Account("1004", "李四", true, "pwd4", 80000, Date(2024, 2, 5), true));

    cout << "初始:\n" << bank.accounts() << endl;

    try
    {
        // AccountSorter::sort(bank.accounts(), SortType::ByAccountID);
        AccountSorter::sort(bank.accounts(), SortType::ByName);
        // AccountSorter::sort(bank.accounts(), SortType::ByBalance);
        // AccountSorter::sort(bank.accounts(), SortType::ByDate);
        // AccountSorter::sortInteractive(bank.accounts());
        // PasswordManager::changePasswordInteractive(bank);

        cout << "操作后:\n" << bank.accounts() << endl;
    }
    catch (const BankException& e)
    {
        cout << "异常: " << e.what() << endl;
    }
    return 0;
}
