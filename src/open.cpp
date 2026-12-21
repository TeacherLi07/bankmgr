#include "open.h"
#include "BankException.h"
#include "input.h"
#include <vector>

void AccountService::openAccount(Bank& bank, std::istream& in, std::ostream& out)
{
    std::string accountID = InputHelper::readAccountID(in, out);
    if (bank.findAccount(accountID) != nullptr)
    {
        throw DuplicateAccountException("错误：该账号已存在！开户失败。");
    }

    std::string ownerName = InputHelper::readName(in, out);
    bool gender = InputHelper::readGender(in, out);
    std::string password = InputHelper::readPassword(in, out);
    long long balance = InputHelper::readMoneyInCents(in, out, "请输入开户金额（单位：元，输入0退出当前操作）: ");
    Date creationDate = InputHelper::readDate(in, out, "请输入开户日期（YYYYMMDD，输入0退出当前操作）: ");
    bool isFixed = InputHelper::readAccountType(in, out);

    Account newAcc(accountID, ownerName, gender, password, balance, creationDate, isFixed);
    bank.addAccount(newAcc);
    out << "开户成功！\n";
}

void AccountService::closeAccount(Bank& bank, std::istream& in, std::ostream& out)
{
    if (bank.accounts().empty())
    {
        out << "当前银行无任何账户信息，销户失败。\n";
        return;
    }

    std::string accountID = InputHelper::readAccountID(in, out, "请输入要注销的账户ID（输入0退出当前操作）: ");
    std::string password = InputHelper::readPassword(in, out, "请输入账户密码（输入0退出当前操作）: ");
    bank.closeAccount(accountID, password);
    out << "销户成功，账户已删除。\n";
}

void AccountService::queryAccount(const Bank& bank, std::istream& in, std::ostream& out)
{
    if (bank.accounts().empty())
    {
        out << "当前银行无任何账户信息！\n";
        return;
    }

    while (true)
    {
        out << "请选择查询方式（输入0退出当前操作）:\n"
            << "1. 按账号查询  2. 按姓名查询  3. 按开户日期查询  4. 查询全部\n";
        char choice = InputHelper::readChoice(in, out);
        if (choice == '0')
        {
            return;
        }
        if (choice == '1')
        {
            std::string targetID = InputHelper::readAccountID(in, out, "请输入要查询的账号（输入0退出当前操作）: ");
            const Account& acc = bank.getAccount(targetID);
            out << "------------------------\n" << acc << "------------------------\n";
            return;
        }
        if (choice == '2')
        {
            std::string targetName = InputHelper::readName(in, out, "请输入要查询的姓名（输入0退出当前操作）: ");
            std::vector<Account> matches = bank.accounts().findByName(targetName);
            if (matches.empty())
            {
                out << "未找到符合条件的账户！\n";
                return;
            }
            for (const auto& acc : matches)
            {
                out << "------------------------\n" << acc;
            }
            out << "------------------------\n";
            return;
        }
        if (choice == '3')
        {
            Date targetDate = InputHelper::readDate(in, out, "请输入要查询的开户日期（YYYYMMDD，输入0退出当前操作）: ");
            std::vector<Account> matches = bank.accounts().findByDate(targetDate);
            if (matches.empty())
            {
                out << "未找到符合条件的账户！\n";
                return;
            }
            for (const auto& acc : matches)
            {
                out << "------------------------\n" << acc;
            }
            out << "------------------------\n";
            return;
        }
        if (choice == '4')
        {
            out << "当前银行所有账户信息:\n" << bank.accounts();
            return;
        }
        out << "错误：查询方式选择无效！请重新输入！\n";
    }
}

void AccountService::deposit(Bank& bank, std::istream& in, std::ostream& out)
{
    std::string accountID = InputHelper::readAccountID(in, out, "请输入存款账户ID（输入0退出）: ");
    Account& acc = bank.getAccount(accountID);

    std::string password = InputHelper::readPassword(in, out, "请输入该账户的密码（输入0退出）: ");
    if (!acc.verifyPassword(password))
    {
        throw AuthenticationException("密码错误！");
    }

    out << "当前账户余额为: " << acc.formatBalance() << " 元\n";
    long long amount = InputHelper::readMoneyInCents(in, out, "请输入存款金额（元，输入0退出）: ");
    acc.deposit(amount);
    out << "存款成功！存款后账户余额为: " << acc.formatBalance() << " 元\n";
}

void AccountService::withdraw(Bank& bank, std::istream& in, std::ostream& out)
{
    std::string accountID = InputHelper::readAccountID(in, out, "请输入取款账户ID（输入0退出）: ");
    Account& acc = bank.getAccount(accountID);

    std::string password = InputHelper::readPassword(in, out, "请输入该账户的密码（输入0退出）: ");
    if (!acc.verifyPassword(password))
    {
        throw AuthenticationException("密码错误！");
    }

    out << "当前账户余额为: " << acc.formatBalance() << " 元\n";
    long long amount = InputHelper::readMoneyInCents(in, out, "请输入取款金额（元，输入0退出）: ");
    acc.withdraw(amount);
    out << "取款成功！取款后账户余额为: " << acc.formatBalance() << " 元\n";
}
