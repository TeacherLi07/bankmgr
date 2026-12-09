#include "Bank.h"
#include "BankException.h"
#include <cctype>
#include <format>
#include <fstream>
#include <utility>

namespace fs = std::filesystem;

Bank::Bank(char bankCode)
{
    char lowerCode = bankCode;
    if (lowerCode >= 'A' && lowerCode <= 'Z')
    {
        lowerCode = lowerCode - 'A' + 'a';
    }
    if (lowerCode < 'a' || lowerCode > 'e')
    {
        throw InvalidInputException(std::format("无效的银行代码: {}", bankCode));
    }
    bankCode_ = lowerCode;
    filename_ = std::format("{}.txt", bankCode_);
}

Bank::Bank(char bankCode, const std::string& filename)
    : Bank(bankCode)
{
    if (filename.empty())
    {
        throw InvalidInputException("文件名不能为空");
    }
    filename_ = filename;
}

void Bank::load()
{
    loadFromFile(getResourcePath(filename_), true);
}

void Bank::loadFromFile(const fs::path& filepath, bool strict)
{
    if (!isValidPath(filepath))
    {
        throw FileIOException("文件路径不合法: " + filepath.string());
    }

    std::ifstream infile(filepath);
    if (!infile.is_open())
    {
        throw FileIOException("无法打开数据文件: " + filepath.string());
    }

    BankList tempList;
    std::string line;
    size_t lineNo = 0;

    while (std::getline(infile, line))
    {
        lineNo++;
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (line.empty())
        {
            continue;
        }

        try
        {
            Account acc = Account::fromStorageString(line);
            if (tempList.findById(acc.accountID()) != nullptr)
            {
                throw DataFormatException("存在重复账号: " + acc.accountID());
            }
            tempList.append(acc);
        }
        catch (const BankException& e)
        {
            if (strict)
            {
                throw DataFormatException(
                    std::format("第 {} 行解析失败: {}", lineNo, e.what()));
            }
        }
    }

    accounts_ = std::move(tempList);
}

void Bank::save() const
{
    saveToFile(getResourcePath(filename_));
}

void Bank::saveToFile(const fs::path& filepath) const
{
    if (!isValidPath(filepath))
    {
        throw FileIOException("保存路径不合法: " + filepath.string());
    }

    std::ofstream outfile(filepath);
    if (!outfile.is_open())
    {
        throw FileIOException("无法写入数据文件: " + filepath.string());
    }

    accounts_.writeStorage(outfile);
    if (!outfile.good())
    {
        throw FileIOException("写入数据文件时发生错误: " + filepath.string());
    }
}

void Bank::addAccount(const Account& acc)
{
    if (acc.isEmpty())
    {
        throw InvalidInputException("不能添加空账户");
    }
    if (accounts_.findById(acc.accountID()) != nullptr)
    {
        throw DuplicateAccountException("该账号已存在: " + acc.accountID());
    }
    accounts_.append(acc);
}

void Bank::closeAccount(const std::string& accountID, const std::string& password)
{
    Account& acc = getAccount(accountID);
    if (!acc.verifyPassword(password))
    {
        throw AuthenticationException("密码错误，销户失败");
    }
    acc.clearBalance();
    accounts_.removeById(accountID);
}

Account* Bank::findAccount(const std::string& accountID)
{
    return accounts_.findById(accountID);
}

const Account* Bank::findAccount(const std::string& accountID) const
{
    return accounts_.findById(accountID);
}

Account& Bank::getAccount(const std::string& accountID)
{
    Account* acc = accounts_.findById(accountID);
    if (acc == nullptr)
    {
        throw AccountNotFoundException("未找到账户: " + accountID);
    }
    return *acc;
}

const Account& Bank::getAccount(const std::string& accountID) const
{
    const Account* acc = accounts_.findById(accountID);
    if (acc == nullptr)
    {
        throw AccountNotFoundException("未找到账户: " + accountID);
    }
    return *acc;
}

fs::path Bank::getResourcePath(const std::string& filename)
{
    fs::path currentPath = fs::current_path();
    fs::path filenamePath(reinterpret_cast<const char8_t*>(filename.c_str()));

    fs::path p = currentPath;
    for (int i = 0; i < 5; ++i)
    {
        if (fs::exists(p / "bankdata") && fs::is_directory(p / "bankdata"))
        {
            return p / "bankdata" / filenamePath;
        }
        if (p.has_parent_path() && p.parent_path() != p)
        {
            p = p.parent_path();
        }
        else
        {
            break;
        }
    }

    return currentPath / "bankdata" / filenamePath;
}

bool Bank::isValidPath(const fs::path& filepath)
{
    try
    {
        if (!filepath.has_filename())
            return false;
        if (filepath.has_parent_path() && !fs::exists(filepath.parent_path()))
            return false;
        return true;
    }
    catch (...)
    {
        return false;
    }
}
