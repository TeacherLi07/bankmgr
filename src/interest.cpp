#include "interest.h"
#include "BankException.h"
#include "input.h"
#include <cmath>
#include <format>

std::string InterestService::formatCents(long long cents)
{
    bool negative = cents < 0;
    long long absCents = negative ? -cents : cents;
    long long yuan = absCents / 100;
    long long fen = absCents % 100;
    return negative ? std::format("-{}.{:02}", yuan, fen)
                    : std::format("{}.{:02}", yuan, fen);
}

InterestResult InterestService::calculate(const Account& account, const Date& maturityDate)
{
    const Date& creationDate = account.creationDate();
    if (maturityDate <= creationDate)
    {
        throw InvalidDateException("到期日期必须晚于开户日期");
    }

    const int totalDays = maturityDate - creationDate;
    int remainingDays = totalDays;
    int depositYears = 0;
    int curYear = creationDate.year();
    const int startMonth = creationDate.month();
    const int startDay = creationDate.day();

    auto daysInNextYear = [startMonth, startDay](int year) {
        int checkYear = (startMonth < 2 || (startMonth == 2 && startDay <= 28)) ? year : year + 1;
        return Date::isLeapYear(checkYear) ? 366 : 365;
    };

    double balance = static_cast<double>(account.balance());

    if (!account.isFixed())
    {
        // 活期年利率：0.35%
        constexpr double demandRate = 0.0035;
        while (remainingDays >= daysInNextYear(curYear))
        {
            balance += balance * demandRate;
            remainingDays -= daysInNextYear(curYear);
            ++curYear;
            ++depositYears;
        }
        if (remainingDays > 0)
        {
            balance += balance * demandRate * 0.5;
        }
    }
    else
    {
        // 定期年利率：第1年 2.75%，第2年 3.35%，第3年及以后 4.00%
        while (remainingDays >= daysInNextYear(curYear))
        {
            ++depositYears;
            double annualRate = 0.04;
            if (depositYears == 1)
                annualRate = 0.0275;
            else if (depositYears == 2)
                annualRate = 0.0335;

            balance += balance * annualRate;
            remainingDays -= daysInNextYear(curYear);
            ++curYear;
        }
        // 仅定期账户非整年部分按定期半年计息（修复原代码缩进导致的分支串扰）
        if (remainingDays > 0)
        {
            double halfRate = 0.04;
            if (depositYears == 0 || depositYears == 1)
                halfRate = 0.0275;
            else if (depositYears == 2)
                halfRate = 0.0335;

            balance += balance * halfRate * 0.5;
        }
    }

    long long totalInCents = std::llround(balance);
    long long interestInCents = totalInCents - account.balance();

    return InterestResult{
        account.accountID(),
        account.ownerName(),
        account.balance(),
        interestInCents,
        totalInCents,
        totalDays,
        depositYears,
        creationDate,
        maturityDate,
        account.isFixed()
    };
}

void InterestService::calculateInteractive(const Bank& bank, std::istream& in, std::ostream& out)
{
    std::string accountID = InputHelper::readAccountID(in, out, "请输入要计算利息的账户ID（输入0退出）: ");
    const Account& account = bank.getAccount(accountID);

    std::string password = InputHelper::readPassword(in, out, "请输入账户密码（输入0退出）: ");
    if (!account.verifyPassword(password))
    {
        throw AuthenticationException("密码错误！");
    }

    Date maturityDate = InputHelper::readDate(in, out, "请输入存款到期日期（YYYYMMDD，输入0退出）: ");
    InterestResult result = calculate(account, maturityDate);

    out << "\n--------- 利息计算结果 ----------\n";
    out << "账户ID: " << result.accountID << '\n';
    out << "账户姓名: " << result.ownerName << '\n';
    out << "账户类型: " << (result.isFixed ? "定期" : "活期") << '\n';
    out << "存款本金: " << formatCents(result.principalInCents) << " 元\n";
    out << "开户日期: " << result.creationDate << '\n';
    out << "到期日期: " << result.maturityDate << '\n';
    out << "存款天数: " << result.depositDays << " 天\n";
    out << "存款年限: " << result.depositYears << " 年\n";
    out << "应得利息: " << formatCents(result.interestInCents) << " 元\n";
    out << "本息合计: " << formatCents(result.totalInCents) << " 元\n";
    out << "----------------------------------\n\n";
}
