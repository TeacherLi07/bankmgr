#include "Account.h"
#include "Bank.h"
#include "BankException.h"
#include "BankLinkedList.h"
#include "Date.h"
#include "RecorrectKey.h"
#include "Sort.h"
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
    cout << "===== wj 排序与改密单元测试 =====" << endl;

    Bank bank('a');
    bank.addAccount(Account("1003", "王芳", false, "pwd3", 30000, Date(2022, 3, 15), false));
    bank.addAccount(Account("1001", "陈思", false, "pwd1", 80000, Date(2023, 5, 20), true));
    bank.addAccount(Account("1002", "小灰灰", true, "pwd2", 50000, Date(2020, 7, 1), true));

    // 1. 测试四种排序
    AccountSorter::sort(bank.accounts(), SortType::ByAccountID);
    CHECK(bank.accounts()[0].accountID() == "1001");
    CHECK(bank.accounts()[2].accountID() == "1003");

    AccountSorter::sort(bank.accounts(), SortType::ByBalance);
    CHECK(bank.accounts()[0].accountID() == "1001");
    CHECK(bank.accounts()[2].accountID() == "1003");

    AccountSorter::sort(bank.accounts(), SortType::ByDate);
    CHECK(bank.accounts()[0].accountID() == "1002");
    CHECK(bank.accounts()[2].accountID() == "1001");

    AccountSorter::sort(bank.accounts(), SortType::ByName);
    // 拼音序: 陈(Chen) < 王(Wang) < 小(Xiao)
    CHECK(bank.accounts()[0].ownerName() == "陈思");
    CHECK(bank.accounts()[1].ownerName() == "王芳");
    CHECK(bank.accounts()[2].ownerName() == "小灰灰");
    cout << "[1] 四种排序（含中文拼音序）测试通过！" << endl;

    // 2. 测试交互式改密（包含错误原密码、新旧相同、成功修改）
    std::istringstream fakeIn("9999\n1001\nwrongpwd\npwd1\npwd1\nnewpass123\n");
    std::ostringstream fakeOut;
    PasswordManager::changePasswordInteractive(bank, fakeIn, fakeOut);

    CHECK(bank.getAccount("1001").verifyPassword("newpass123"));
    CHECK(!bank.getAccount("1001").verifyPassword("pwd1"));
    cout << "[2] 密码修改与异常恢复测试通过！" << endl;

    cout << "===== wj 全部测试通过！ =====" << endl;
    return 0;
}
