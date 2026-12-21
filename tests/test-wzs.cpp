#include "Bank.h"
#include "BankException.h"
#include "input.h"
#include "interest.h"
#include "transfer_accounts.h"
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
    Bank bankA('a');
    bankA.addAccount(Account("20001", "李四", true, "pass1", 100000, Date(2024, 1, 1), false));
    bankA.addAccount(Account("20002", "赵六", true, "pass2", 100000, Date(2022, 1, 1), true));
    bankA.addAccount(Account("30001", "甲", true, "pw1", 1000000, Date(2024, 1, 1), false));

    Bank bankB('b');
    bankB.addAccount(Account("40001", "丙", true, "pw3", 20000, Date(2024, 1, 1), true));

    cout << "银行 a:\n" << bankA.accounts() << endl;
    cout << "银行 b:\n" << bankB.accounts() << endl;

    try
    {

        InterestService::calculateInteractive(bankA);

        // long long amountCents = InputHelper::readMoneyInCents();
        // long long fee = TransferService::calculateFee(true, amountCents);
        // cout << "跨行手续费: " << InterestService::formatCents(fee) << " 元" << endl;

        // std::string fromID = InputHelper::readAccountID(cin, cout, "转出账号: ");
        // std::string pwd = InputHelper::readPassword(cin, cout, "密码: ");
        // std::string toID = InputHelper::readAccountID(cin, cout, "银行 b 收款账号: ");
        // long long amountCents = InputHelper::readMoneyInCents();
        // TransferResult res = TransferService::transfer(bankA, bankB, fromID, pwd, toID, amountCents);
        // cout << "转账成功，手续费: " << InterestService::formatCents(res.feeInCents)
        //      << " 元，转出方余额: " << InterestService::formatCents(res.sourceBalanceAfter) << " 元" << endl;
    }
    catch (const BankException& e)
    {
        cout << "异常: " << e.what() << endl;
    }
    return 0;
}
