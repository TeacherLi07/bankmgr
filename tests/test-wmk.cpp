#include "Bank.h"
#include "BankException.h"
#include <cstdlib>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

using std::cerr;
using std::cout;
using std::endl;

#define CHECK(cond)                                                               \
    do                                                                            \
    {                                                                             \
        if (!(cond))                                                              \
        {                                                                         \
            cerr << "断言失败: " << #cond << " (" << __FILE__ << ":" << __LINE__  \
                 << ")" << endl;                                                  \
            std::exit(1);                                                         \
        }                                                                         \
    } while (false)

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    cout << "===== wmk 账户基础操作单元测试（OOP版） =====" << endl;

    Bank bank('a');
    Account testAcc("1001", "TestUser", true, "123456", 1000, Date(2024, 1, 1), false);
    bank.addAccount(testAcc);

    // 1. 查找账户
    Account* found = bank.findAccount("1001");
    CHECK(found != nullptr && found->accountID() == "1001");
    CHECK(bank.findAccount("9999") == nullptr);

    // 2. 密码校验
    CHECK(found->verifyPassword("123456"));
    CHECK(!found->verifyPassword("wrong"));

    // 3. 存款
    found->deposit(500);
    CHECK(found->balance() == 1500);

    // 4. 取款（不足时抛异常）
    bool threw = false;
    try
    {
        found->withdraw(2000);
    }
    catch (const InsufficientFundsException&)
    {
        threw = true;
    }
    CHECK(threw);
    CHECK(found->balance() == 1500);

    found->withdraw(300);
    CHECK(found->balance() == 1200);

    cout << "===== wmk 全部测试通过！ =====" << endl;
    return 0;
}
