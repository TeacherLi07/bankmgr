#include "Bank.h"
#include "BankException.h"
#include "interest.h"
#include "transfer_accounts.h"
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

template <typename ExceptionType, typename Func>
void expectThrows(Func&& fn)
{
    bool threw = false;
    try
    {
        fn();
    }
    catch (const ExceptionType&)
    {
        threw = true;
    }
    CHECK(threw);
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    cout << "===== wzs 利息计算与转账单元测试 =====" << endl;

    // 1. 活期账户利息计算（验证不再叠加定期半年利息，且使用精确天数差）
    {
        Account demandAcc("20001", "李四", true, "pass1", 100000, Date(2024, 1, 1), false);
        InterestResult res = InterestService::calculate(demandAcc, Date(2024, 7, 1));
        CHECK(res.depositDays == 182);
        CHECK(res.depositYears == 0);
        // 活期半年利息：100000 * 0.0035 * 0.5 = 175 分（1.75 元）
        CHECK(res.interestInCents == 175);
        CHECK(res.totalInCents == 100175);
    }

    // 2. 活期账户满一年（含闰年 366 天）+ 零头半年计息
    {
        Account demandAcc("20002", "王五", false, "pass2", 100000, Date(2024, 1, 1), false);
        InterestResult res = InterestService::calculate(demandAcc, Date(2025, 1, 1));
        CHECK(res.depositDays == 366);
        CHECK(res.depositYears == 1);
        // 一整年活期：100000 * 0.0035 = 350 分
        CHECK(res.interestInCents == 350);
        CHECK(res.totalInCents == 100350);
    }

    // 3. 定期账户复利计算（2年整 + 1天）
    {
        Account fixedAcc("20003", "赵六", true, "pass3", 100000, Date(2022, 1, 1), true);
        InterestResult res = InterestService::calculate(fixedAcc, Date(2024, 1, 2));
        CHECK(res.depositDays == 731);
        CHECK(res.depositYears == 2);
        // 第1年: 100000 * 1.0275 = 102750
        // 第2年: 102750 * 1.0335 = 106192.125
        // 非整年半年按第2年利率: 106192.125 * (1 + 0.0335 * 0.5) = 107970.84309375 -> 107971
        CHECK(res.totalInCents == 107971);
        CHECK(res.interestInCents == 7971);
    }

    // 4. 利息计算到期日非法（早于或等于开户日）与交互输出分位精度检查
    {
        Account acc("20004", "孙七", true, "pass4", 100000, Date(2024, 5, 1), false);
        expectThrows<InvalidDateException>([&] {
            InterestService::calculate(acc, Date(2024, 5, 1));
        });
        expectThrows<InvalidDateException>([&] {
            InterestService::calculate(acc, Date(2024, 4, 30));
        });

        Bank bank('a');
        bank.addAccount(acc);
        std::istringstream in("20004\npass4\n20241101\n");
        std::ostringstream out;
        InterestService::calculateInteractive(bank, in, out);
        CHECK(out.str().find("1.75") != std::string::npos);
        CHECK(out.str().find("1001.75") != std::string::npos);
    }

    // 5. 手续费计算（同行 0、跨行 1%、跨行封顶 50 元）
    {
        CHECK(TransferService::calculateFee(false, 100000) == 0);
        CHECK(TransferService::calculateFee(true, 10000) == 100);
        CHECK(TransferService::calculateFee(true, 1999) == 20);
        CHECK(TransferService::calculateFee(true, 600000) == 5000);
        expectThrows<InvalidInputException>([] {
            TransferService::calculateFee(true, 0);
        });
    }

    // 6. 同行转账与跨行转账（正常路径）
    {
        Bank bankA('a');
        Bank bankB('b');
        bankA.addAccount(Account("30001", "甲", true, "pw1", 1000000, Date(2024, 1, 1), false));
        bankA.addAccount(Account("30002", "乙", false, "pw2", 50000, Date(2024, 1, 1), false));
        bankB.addAccount(Account("40001", "丙", true, "pw3", 20000, Date(2024, 1, 1), true));

        // 同行转账：100.00 元，手续费 0
        TransferResult sameRes = TransferService::transfer(bankA, bankA, "30001", "pw1", "30002", 10000);
        CHECK(sameRes.feeInCents == 0);
        CHECK(bankA.getAccount("30001").balance() == 990000);
        CHECK(bankA.getAccount("30002").balance() == 60000);

        // 跨行转账：1000.00 元，手续费 10.00 元
        TransferResult crossRes = TransferService::transfer(bankA, bankB, "30001", "pw1", "40001", 100000);
        CHECK(crossRes.feeInCents == 1000);
        CHECK(bankA.getAccount("30001").balance() == 889000);
        CHECK(bankB.getAccount("40001").balance() == 120000);

        // 跨行大额转账：6000.00 元，手续费封顶 50.00 元
        TransferResult capRes = TransferService::transfer(bankA, bankB, "30001", "pw1", "40001", 600000);
        CHECK(capRes.feeInCents == 5000);
        CHECK(bankA.getAccount("30001").balance() == 284000);
        CHECK(bankB.getAccount("40001").balance() == 720000);
    }

    // 7. 转账异常路径与状态回滚检查（余额不因失败发生变动）
    {
        Bank bankA('a');
        Bank bankB('b');
        bankA.addAccount(Account("50001", "甲", true, "pw1", 10000, Date(2024, 1, 1), false));
        bankB.addAccount(Account("60001", "乙", false, "pw2", 20000, Date(2024, 1, 1), false));

        // 禁止转给自己
        expectThrows<InvalidInputException>([&] {
            TransferService::transfer(bankA, bankA, "50001", "pw1", "50001", 1000);
        });
        // 收款方不存在
        expectThrows<AccountNotFoundException>([&] {
            TransferService::transfer(bankA, bankB, "50001", "pw1", "99999", 1000);
        });
        // 密码错误
        expectThrows<AuthenticationException>([&] {
            TransferService::transfer(bankA, bankB, "50001", "wrong", "60001", 1000);
        });
        // 余额恰好够本金但不够手续费（100.00 元 + 1.00 元手续费 > 100.00 元余额）
        expectThrows<InsufficientFundsException>([&] {
            TransferService::transfer(bankA, bankB, "50001", "pw1", "60001", 10000);
        });
        // 金额 <= 0
        expectThrows<InvalidInputException>([&] {
            TransferService::transfer(bankA, bankB, "50001", "pw1", "60001", 0);
        });

        // 验证双方余额均未改变
        CHECK(bankA.getAccount("50001").balance() == 10000);
        CHECK(bankB.getAccount("60001").balance() == 20000);
    }

    // 8. 交互式取消操作检查
    {
        Bank bankA('a');
        bankA.addAccount(Account("70001", "甲", true, "pw1", 10000, Date(2024, 1, 1), false));
        std::istringstream in("0\n");
        std::ostringstream out;
        expectThrows<OperationCancelledException>([&] {
            TransferService::transferInteractive(bankA, in, out);
        });
    }

    cout << "===== wzs 全部测试通过！ =====" << endl;
    return 0;
}
