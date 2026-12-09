#include "Account.h"
#include "BankException.h"
#include <format>
#include <iomanip>
#include <sstream>

// 强制字符串字面量为 UTF-8 编码，兼容文件读写与控制台输出
#define U8(s) reinterpret_cast<const char*>(u8##s)

void Account::validateAccountID(const std::string& accountID)
{
    if (accountID.empty())
    {
        throw InvalidInputException("账号不能为空");
    }
    for (char ch : accountID)
    {
        if (ch < '0' || ch > '9')
        {
            throw InvalidInputException("账号只能包含数字: " + accountID);
        }
    }
}

void Account::validateOwnerName(const std::string& ownerName)
{
    if (ownerName.empty())
    {
        throw InvalidInputException("开户人姓名不能为空");
    }
}

void Account::validatePassword(const std::string& password)
{
    if (password.empty())
    {
        throw AuthenticationException("密码不能为空");
    }
    if (password.find(' ') != std::string::npos)
    {
        throw AuthenticationException("密码不能包含空格");
    }
}

Account::Account(const std::string& accountID,
                 const std::string& ownerName,
                 bool gender,
                 const std::string& password,
                 long long balanceInCents,
                 const Date& creationDate,
                 bool isFixed)
    : accountID_(accountID),
      ownerName_(ownerName),
      gender_(gender),
      password_(password),
      balance_(balanceInCents),
      creationDate_(creationDate),
      isFixed_(isFixed)
{
    validateAccountID(accountID_);
    validateOwnerName(ownerName_);
    validatePassword(password_);
    if (balance_ < 0)
    {
        throw InvalidInputException("账户余额不能为负数");
    }
}

void Account::setOwnerName(const std::string& ownerName)
{
    validateOwnerName(ownerName);
    ownerName_ = ownerName;
}

bool Account::verifyPassword(const std::string& pwd) const
{
    return password_ == pwd;
}

void Account::changePassword(const std::string& oldPwd, const std::string& newPwd)
{
    if (!verifyPassword(oldPwd))
    {
        throw AuthenticationException("原密码错误");
    }
    validatePassword(newPwd);
    if (newPwd == password_)
    {
        throw InvalidInputException("新密码不能与原密码相同");
    }
    password_ = newPwd;
}

void Account::deposit(long long amountInCents)
{
    if (amountInCents <= 0)
    {
        throw InvalidInputException("存款金额必须大于0");
    }
    balance_ += amountInCents;
}

void Account::withdraw(long long amountInCents)
{
    if (amountInCents <= 0)
    {
        throw InvalidInputException("取款金额必须大于0");
    }
    if (amountInCents > balance_)
    {
        throw InsufficientFundsException("账户余额不足");
    }
    balance_ -= amountInCents;
}

std::string Account::formatBalance() const
{
    long long yuan = balance_ / 100;
    long long fen = balance_ % 100;
    if (fen < 0)
        fen = -fen;
    return std::format("{}.{:02}", yuan, fen);
}

std::string Account::toStorageString() const
{
    return std::format("\"{}\" \"{}\" {} \"{}\" {} {} {}",
                       accountID_,
                       ownerName_,
                       (gender_ ? U8("男") : U8("女")),
                       password_,
                       formatBalance(),
                       creationDate_.toCompactString(),
                       (isFixed_ ? U8("定期") : U8("活期")));
}

Account Account::fromStorageString(const std::string& line)
{
    std::istringstream ss(line);
    std::string id, name, genderStr, pwd, balanceStr, dateStr, typeStr;

    if (!(ss >> std::quoted(id)
             >> std::quoted(name)
             >> genderStr
             >> std::quoted(pwd)
             >> balanceStr
             >> dateStr
             >> typeStr))
    {
        throw DataFormatException("账户数据字段缺失或引号格式错误");
    }

    std::string extra;
    if (ss >> extra)
    {
        throw DataFormatException("账户数据存在多余字段: " + extra);
    }

    bool gender = true;
    if (genderStr == U8("男"))
        gender = true;
    else if (genderStr == U8("女"))
        gender = false;
    else
        throw DataFormatException("非法的性别字段: " + genderStr);

    if (balanceStr.length() < 4 || balanceStr[balanceStr.length() - 3] != '.')
    {
        throw DataFormatException("非法的金额格式: " + balanceStr);
    }
    std::string centsStr = balanceStr;
    centsStr.erase(centsStr.length() - 3, 1);
    for (char ch : centsStr)
    {
        if (ch < '0' || ch > '9')
        {
            throw DataFormatException("金额包含非法字符: " + balanceStr);
        }
    }

    long long balance = 0;
    try
    {
        balance = std::stoll(centsStr);
    }
    catch (...)
    {
        throw DataFormatException("金额数值超出范围: " + balanceStr);
    }

    if (dateStr.length() != 8)
    {
        throw DataFormatException("日期长度必须为8位(YYYYMMDD): " + dateStr);
    }
    Date creationDate = Date::parse(dateStr);

    bool isFixed = false;
    if (typeStr == U8("定期"))
        isFixed = true;
    else if (typeStr == U8("活期"))
        isFixed = false;
    else
        throw DataFormatException("非法的账户类型: " + typeStr);

    return Account(id, name, gender, pwd, balance, creationDate, isFixed);
}

bool Account::operator==(const Account& other) const
{
    return accountID_ == other.accountID_ &&
           ownerName_ == other.ownerName_ &&
           gender_ == other.gender_ &&
           password_ == other.password_ &&
           balance_ == other.balance_ &&
           creationDate_ == other.creationDate_ &&
           isFixed_ == other.isFixed_;
}

bool Account::operator!=(const Account& other) const
{
    return !(*this == other);
}

bool Account::operator<(const Account& other) const
{
    return accountID_ < other.accountID_;
}

std::ostream& operator<<(std::ostream& os, const Account& acc)
{
    os << "账户ID: " << acc.accountID_ << '\n'
       << "账户姓名: " << acc.ownerName_ << '\n'
       << "账户性别: " << (acc.gender_ ? U8("男") : U8("女")) << '\n'
       << "账户余额: " << acc.formatBalance() << " 元\n"
       << "账户创建日期: " << acc.creationDate_ << '\n'
       << "账户类型: " << (acc.isFixed_ ? U8("定期") : U8("活期")) << '\n';
    return os;
}

std::istream& operator>>(std::istream& is, Account& acc)
{
    std::string line;
    if (!std::getline(is, line))
    {
        return is;
    }
    if (!line.empty() && line.back() == '\r')
    {
        line.pop_back();
    }
    acc = Account::fromStorageString(line);
    return is;
}
