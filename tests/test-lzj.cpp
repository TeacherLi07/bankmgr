#include "Bank.h"
#include "BankException.h"
#include "input.h"
#include "open.h"
#include <cstdlib>
#include <iostream>
#include <sstream>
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
    cout << "===== lzj 开户/销户/查询/存取款单元测试 =====" << endl;

    Bank bank('a');

    // 1. 测试开户（含 19.99 元精度校验）
    {
        std::istringstream in("10001\n张三\n1\npwd123\n19.99\n20240229\n2\n");
        std::ostringstream out;
        AccountService::openAccount(bank, in, out);
        CHECK(bank.accounts().size() == 1);
        CHECK(bank.getAccount("10001").balance() == 1999);
        CHECK(bank.getAccount("10001").creationDate() == Date(2024, 2, 29));
    }

    // 2. 测试重复开户异常
    {
        std::istringstream in("10001\n");
        std::ostringstream out;
        bool threw = false;
        try
        {
            AccountService::openAccount(bank, in, out);
        }
        catch (const DuplicateAccountException&)
        {
            threw = true;
        }
        CHECK(threw);
    }

    // 3. 测试存款与取款（含余额不足异常）
    {
        std::istringstream in("10001\npwd123\n10.01\n");
        std::ostringstream out;
        AccountService::deposit(bank, in, out);
        CHECK(bank.getAccount("10001").balance() == 3000);
    }
    {
        std::istringstream in("10001\npwd123\n50.00\n");
        std::ostringstream out;
        bool threw = false;
        try
        {
            AccountService::withdraw(bank, in, out);
        }
        catch (const InsufficientFundsException&)
        {
            threw = true;
        }
        CHECK(threw);
    }

    // 4. 测试查询（按账号与按姓名）
    {
        std::istringstream in("2\n张三\n");
        std::ostringstream out;
        AccountService::queryAccount(bank, in, out);
        CHECK(out.str().find("10001") != std::string::npos);
        CHECK(out.str().find("30.00") != std::string::npos);
    }

    // 5. 测试输入0取消操作异常
    {
        std::istringstream in("0\n");
        std::ostringstream out;
        bool threw = false;
        try
        {
            AccountService::openAccount(bank, in, out);
        }
        catch (const OperationCancelledException&)
        {
            threw = true;
        }
        CHECK(threw);
    }

    // 6. 测试销户
    {
        std::istringstream in("10001\npwd123\n");
        std::ostringstream out;
        AccountService::closeAccount(bank, in, out);
        CHECK(bank.accounts().empty());
    }

    cout << "===== lzj 全部测试通过！ =====" << endl;
    return 0;
}
