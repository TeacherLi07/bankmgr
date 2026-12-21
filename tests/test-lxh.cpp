#include "Account.h"
#include "Bank.h"
#include "BankException.h"
#include "BankLinkedList.h"
#include "Date.h"
#include <iostream>
#include <string>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#endif

using std::cin;
using std::cout;
using std::endl;

void testDate()
{
    cout << "请输入第一个日期（YYYYMMDD 或 YYYY-MM-DD）: ";
    Date d1;
    cin >> d1;
    cout << "d1 = " << d1 << endl;

    Date d2 = d1;
    Date prev = d2++;
    cout << "d2++ 返回 " << prev << "，之后 d2 = " << d2 << endl;
    ++d2;
    cout << "++d2 后 d2 = " << d2 << endl;

    cout << "请输入第二个日期: ";
    Date d3;
    cin >> d3;
    cout << "d3 - d1 = " << (d3 - d1) << " 天" << endl;
    cout << "d1 == d3: " << (d1 == d3 ? "是" : "否") << endl;
    cout << "d1 < d3:  " << (d1 < d3 ? "是" : "否") << endl;
}

void testAccount()
{
    Account acc("10001", "张三", true, "pass123", 1999, Date(2023, 5, 1), false);
    cout << acc << endl;

    long long depositCents = 0;
    cout << "请输入存款金额（分）: ";
    cin >> depositCents;
    acc.deposit(depositCents);
    cout << "存款后余额: " << acc.formatBalance() << " 元" << endl;

    long long withdrawCents = 0;
    cout << "请输入取款金额（分）: ";
    cin >> withdrawCents;
    acc.withdraw(withdrawCents);
    cout << "取款后余额: " << acc.formatBalance() << " 元" << endl;

    std::string oldPwd, newPwd;
    cout << "请输入原密码 新密码: ";
    cin >> oldPwd >> newPwd;
    acc.changePassword(oldPwd, newPwd);
    cout << "修改后验证新密码: " << (acc.verifyPassword(newPwd) ? "通过" : "失败") << endl;
}

void testBankList()
{
    BankList list;
    list.append(Account("1001", "李四", true, "p1", 50000, Date(2022, 1, 1), false));
    list += Account("1002", "王五", false, "p2", 120000, Date(2023, 2, 2), true);
    list += Account("1003", "赵六", true, "p3", 30000, Date(2022, 1, 1), false);
    cout << "原链表:\n" << list << endl;

    BankList copied(list);
    copied.findById("1001")->deposit(10000);
    cout << "拷贝后给 1001 存 100 元:" << endl;
    cout << "原链表 1001: " << list.findById("1001")->formatBalance() << " 元" << endl;
    cout << "拷贝表 1001: " << copied.findById("1001")->formatBalance() << " 元" << endl;

    BankList moved(std::move(copied));
    cout << "移动后 moved 大小: " << moved.size() << "，copied 为空: " << copied.empty() << endl;

    std::string id;
    cout << "请输入要删除的账号: ";
    cin >> id;
    list.removeById(id);
    cout << "删除后:\n" << list << endl;

    size_t idx = 0;
    cout << "请输入要访问的下标: ";
    cin >> idx;
    cout << list[idx] << endl;
}

void testBankFile()
{
    char code = 'a';
    cout << "请输入银行编号（a-e）: ";
    cin >> code;
    Bank bank(code);
    bank.load();
    cout << "加载了 " << bank.accounts().size() << " 个账户" << endl;

    std::string id;
    cout << "请输入要查找的账号: ";
    cin >> id;
    cout << bank.getAccount(id) << endl;
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    try
    {
        testDate();
        // testAccount();
        // testBankList();
        // testBankFile();
    }
    catch (const BankException& e)
    {
        cout << "异常: " << e.what() << endl;
    }
    return 0;
}
