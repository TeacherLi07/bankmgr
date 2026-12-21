#include "Bank.h"
#include "BankException.h"
#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

using std::cin;
using std::cout;
using std::endl;

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    Bank bank('a');
    bank.addAccount(Account("1001", "TestUser", true, "123456", 1000, Date(2024, 1, 1), false));
    cout << bank.accounts() << endl;

    try
    {

        // 查找账户
        std::string id;
        cout << "输入要查找的账号: ";
        cin >> id;
        Account* found = bank.findAccount(id);
        if (found != nullptr)
            cout << *found << endl;
        else
            cout << "没找到" << endl;

        // std::string pwd;
        // cout << "输入密码: ";
        // cin >> pwd;
        // cout << (bank.getAccount("1001").verifyPassword(pwd) ? "正确" : "错误") << endl;

        // long long addCents = 0;
        // cout << "输入存款（分）: ";
        // cin >> addCents;
        // bank.getAccount("1001").deposit(addCents);
        // cout << "余额: " << bank.getAccount("1001").formatBalance() << " 元" << endl;

        // long long subCents = 0;
        // cout << "输入取款（分）: ";
        // cin >> subCents;
        // bank.getAccount("1001").withdraw(subCents);
        // cout << "余额: " << bank.getAccount("1001").formatBalance() << " 元" << endl;
    }
    catch (const BankException& e)
    {
        cout << "异常: " << e.what() << endl;
    }
    return 0;
}
