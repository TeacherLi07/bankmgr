#include "input.h"
#include "BankException.h"
#include <cmath>

static std::string readLineOrCancel(std::istream& in)
{
    std::string line;
    if (!std::getline(in, line))
    {
        throw OperationCancelledException();
    }
    if (!line.empty() && line.back() == '\r')
    {
        line.pop_back();
    }
    if (line == "0")
    {
        throw OperationCancelledException();
    }
    return line;
}

char InputHelper::readChoice(std::istream& in, std::ostream& out, const std::string& prompt)
{
    while (true)
    {
        out << prompt << '\n';
        std::string line;
        if (!std::getline(in, line))
        {
            throw OperationCancelledException();
        }
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (line.length() == 1)
        {
            return line[0];
        }
        out << "输入错误，请重新输入！\n";
    }
}

std::string InputHelper::readAccountID(std::istream& in, std::ostream& out, const std::string& prompt)
{
    while (true)
    {
        out << prompt;
        std::string line = readLineOrCancel(in);
        if (line.empty())
        {
            out << "输入不能为空，请重新输入！\n";
            continue;
        }
        bool allDigits = true;
        for (char ch : line)
        {
            if (ch < '0' || ch > '9')
            {
                allDigits = false;
                break;
            }
        }
        if (allDigits)
        {
            return line;
        }
        out << "账号只能包含数字，请重新输入！\n";
    }
}

std::string InputHelper::readName(std::istream& in, std::ostream& out, const std::string& prompt)
{
    while (true)
    {
        out << prompt;
        std::string line = readLineOrCancel(in);
        if (!line.empty())
        {
            return line;
        }
        out << "姓名不能为空，请重新输入！\n";
    }
}

std::string InputHelper::readPassword(std::istream& in, std::ostream& out, const std::string& prompt)
{
    while (true)
    {
        out << prompt;
        std::string line = readLineOrCancel(in);
        if (line.empty())
        {
            out << "密码不能为空，请重新输入！\n";
            continue;
        }
        if (line.find(' ') != std::string::npos)
        {
            out << "密码不能包含空格，请重新输入！\n";
            continue;
        }
        return line;
    }
}

bool InputHelper::readGender(std::istream& in, std::ostream& out)
{
    while (true)
    {
        out << "请输入性别（男性:1，女性:2，输入0退出当前操作）: ";
        std::string line = readLineOrCancel(in);
        if (line == "1")
            return true;
        if (line == "2")
            return false;
        out << "性别输入错误！请重新输入！\n";
    }
}

long long InputHelper::readMoneyInCents(std::istream& in, std::ostream& out, const std::string& prompt)
{
    while (true)
    {
        out << prompt;
        std::string line = readLineOrCancel(in);
        if (line.empty())
        {
            out << "输入不能为空，请重新输入！\n";
            continue;
        }
        try
        {
            double yuan = std::stod(line);
            long long cents = std::llround(yuan * 100.0);
            if (cents < 0)
            {
                out << "金额不能为负数，请重新输入！\n";
                continue;
            }
            return cents;
        }
        catch (...)
        {
            out << "输入的金额格式有误，请重新输入！\n";
        }
    }
}

Date InputHelper::readDate(std::istream& in, std::ostream& out, const std::string& prompt)
{
    while (true)
    {
        out << prompt;
        std::string line = readLineOrCancel(in);
        try
        {
            return Date::parse(line);
        }
        catch (const InvalidDateException& e)
        {
            out << e.what() << "，请重新输入！\n";
        }
    }
}

bool InputHelper::readAccountType(std::istream& in, std::ostream& out)
{
    while (true)
    {
        out << "请选择账户类型（定期:1，活期:2，输入0退出当前操作）: ";
        std::string line = readLineOrCancel(in);
        if (line == "1")
            return true;
        if (line == "2")
            return false;
        out << "请输入正确的账户类型！请重新输入！\n";
    }
}
