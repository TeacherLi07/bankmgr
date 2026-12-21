#include "Account.h"
#include "Bank.h"
#include "BankException.h"
#include "BankLinkedList.h"
#include "Date.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#endif

namespace fs = std::filesystem;
using std::cerr;
using std::cout;
using std::endl;

// 不受 Release 模式 NDEBUG 影响的断言宏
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

static void testDate()
{
    cout << "[1] 测试 Date 类与运算符重载..." << endl;
    Date d1(2020, 2, 28);
    Date d2 = d1++;
    CHECK(d2 == Date(2020, 2, 28));
    CHECK(d1 == Date(2020, 2, 29));
    ++d1;
    CHECK(d1 == Date(2020, 3, 1));

    Date d3(2021, 1, 1);
    CHECK(d3 - Date(2020, 1, 1) == 366);
    CHECK(Date(2020, 1, 1) - d3 == -366);
    CHECK(Date(2020, 2, 29) < d3);
    CHECK(d3 >= Date(2021, 1, 1));

    // 友元流输出与输入
    std::ostringstream oss;
    oss << Date(2025, 12, 9);
    CHECK(oss.str() == "2025-12-09");

    std::istringstream iss("20240229");
    Date parsed;
    iss >> parsed;
    CHECK(parsed == Date(2024, 2, 29));

    bool threw = false;
    try
    {
        Date bad(2023, 2, 29);
    }
    catch (const InvalidDateException&)
    {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try
    {
        std::istringstream badIss("20231301");
        Date dBad;
        badIss >> dBad;
    }
    catch (const InvalidDateException&)
    {
        threw = true;
    }
    CHECK(threw);
    cout << "    Date 测试通过！" << endl;
}

static void testAccount()
{
    cout << "[2] 测试 Account 类封装、金额精度与友元流..." << endl;
    Account acc("10001", "张三", true, "pass123", 1999, Date(2023, 5, 1), false);
    CHECK(acc.formatBalance() == "19.99");
    CHECK(acc.verifyPassword("pass123"));
    CHECK(!acc.verifyPassword("wrong"));

    acc.deposit(1);
    CHECK(acc.formatBalance() == "20.00");
    acc.withdraw(500);
    CHECK(acc.balance() == 1500);

    bool threw = false;
    try
    {
        acc.withdraw(9999);
    }
    catch (const InsufficientFundsException&)
    {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try
    {
        acc.changePassword("wrong", "newpass");
    }
    catch (const AuthenticationException&)
    {
        threw = true;
    }
    CHECK(threw);

    acc.changePassword("pass123", "newpass");
    CHECK(acc.verifyPassword("newpass"));

    // 序列化往返与含空格姓名
    Account spaceAcc("3123131", "小甜甜 布莱尼", false, "britney123", 200000, Date(2025, 12, 30), false);
    std::string stored = spaceAcc.toStorageString();
    Account restored = Account::fromStorageString(stored);
    CHECK(restored == spaceAcc);

    // 友元 >> 与 <<
    std::istringstream accIn(stored + "\n");
    Account streamAcc;
    accIn >> streamAcc;
    CHECK(streamAcc == spaceAcc);

    std::ostringstream accOut;
    accOut << streamAcc;
    CHECK(accOut.str().find("britney123") == std::string::npos); // 不应暴露密码

    threw = false;
    try
    {
        Account::fromStorageString("\"123\" \"测试\" 男 \"pwd\" 12.3a 20230101 活期");
    }
    catch (const DataFormatException&)
    {
        threw = true;
    }
    CHECK(threw);
    cout << "    Account 测试通过！" << endl;
}

static void testBankListRuleOfFive()
{
    cout << "[3] 测试 BankList 手动链表、Rule of Five 与运算符..." << endl;
    BankList list;
    CHECK(list.empty());

    Account a1("1001", "李四", true, "p1", 50000, Date(2022, 1, 1), false);
    Account a2("1002", "王五", false, "p2", 120000, Date(2023, 2, 2), true);
    Account a3("1003", "李四", true, "p3", 30000, Date(2022, 1, 1), false);

    list.append(a1);
    list += a2;
    list += a3;
    CHECK(list.size() == 3);
    CHECK(list[1].accountID() == "1002");

    // 越界异常
    bool threw = false;
    try
    {
        (void)list[3];
    }
    catch (const IndexOutOfRangeException&)
    {
        threw = true;
    }
    CHECK(threw);

    // 深拷贝构造与赋值独立性
    BankList copied(list);
    CHECK(copied == list);
    copied.findById("1001")->deposit(10000);
    CHECK(list.findById("1001")->balance() == 50000);
    CHECK(copied != list);

    BankList assigned;
    assigned.append(a1);
    assigned = list;
    CHECK(assigned == list);

    // 移动构造与移动后安全复用
    BankList moved(std::move(assigned));
    CHECK(moved == list);
    CHECK(assigned.empty());
    assigned.append(a1);
    CHECK(assigned.size() == 1);

    // 排序与筛选
    list.sortWith([](const Account& lhs, const Account& rhs) {
        return lhs.balance() > rhs.balance();
    });
    CHECK(list[0].accountID() == "1002");
    CHECK(list.findByName("李四").size() == 2);
    CHECK(list.findByDate(Date(2022, 1, 1)).size() == 2);

    list.removeById("1002");
    CHECK(list.size() == 2);

    threw = false;
    try
    {
        list.removeById("9999");
    }
    catch (const AccountNotFoundException&)
    {
        threw = true;
    }
    CHECK(threw);
    cout << "    BankList 测试通过！" << endl;
}

static void testBankFileIO()
{
    cout << "[4] 测试 Bank 文件加载/保存与异常鲁棒性..." << endl;
    Bank bankA('a');
    bankA.load();
    CHECK(bankA.accounts().size() == 18);
    CHECK(bankA.findAccount("032049823") != nullptr);
    CHECK(bankA.findAccount("3123131")->ownerName() == "小甜甜 布莱尼");
    CHECK(bankA.findAccount("12837983")->formatBalance() == "1000000000000.00");
    CHECK(bankA.findAccount("622900000000000001")->creationDate() == Date(2020, 2, 29));
    CHECK(bankA.findAccount("622900000000000001")->balance() == 1999);
    CHECK(bankA.findAccount("622900000000000002")->balance() == 1);

    // 重复开户与销户异常
    bool threw = false;
    try
    {
        bankA.addAccount(*bankA.findAccount("032049823"));
    }
    catch (const DuplicateAccountException&)
    {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try
    {
        bankA.closeAccount("032049823", "wrong_pwd");
    }
    catch (const AuthenticationException&)
    {
        threw = true;
    }
    CHECK(threw);

    // 临时文件保存与重新加载往返
    fs::path tempFile = fs::temp_directory_path() / "bankmgr_test_lxh.txt";
    bankA.saveToFile(tempFile);
    Bank bankReload('b');
    bankReload.loadFromFile(tempFile);
    CHECK(bankReload.accounts() == bankA.accounts());

    // 损坏行严格模式与容错模式测试
    {
        std::ofstream badOut(tempFile);
        badOut << "\"1001\" \"正常\" 男 \"123456\" 100.00 20240101 活期\n";
        badOut << "\"1002\" \"坏日期\" 女 \"123456\" 100.00 20230230 定期\n";
    }
    threw = false;
    try
    {
        bankReload.loadFromFile(tempFile, true);
    }
    catch (const DataFormatException&)
    {
        threw = true;
    }
    CHECK(threw);

    bankReload.loadFromFile(tempFile, false);
    CHECK(bankReload.accounts().size() == 1);
    CHECK(bankReload.findAccount("1001") != nullptr);

    fs::remove(tempFile);

    threw = false;
    try
    {
        bankReload.loadFromFile(fs::temp_directory_path() / "nonexistent_bank_999.txt");
    }
    catch (const FileIOException&)
    {
        threw = true;
    }
    CHECK(threw);

    cout << "    Bank 文件读写与异常测试通过！" << endl;
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    cout << "===== lxh OOP 数据结构单元测试 =====" << endl;
    testDate();
    testAccount();
    testBankListRuleOfFive();
    testBankFileIO();
    cout << "===== 全部测试通过！ =====" << endl;
    return 0;
}
