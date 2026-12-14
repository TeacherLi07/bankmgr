#pragma once

#include "BankLinkedList.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

/**
 * @brief 账户排序类型枚举
 */
enum class SortType
{
    ByAccountID = 1,
    ByName = 2,
    ByBalance = 3,
    ByDate = 4
};

/**
 * @brief 按开户人姓名排序比较器（Windows 下使用拼音序）
 */
struct NameCmp
{
    bool operator()(const Account& a, const Account& b) const
    {
#ifdef _WIN32
        auto toWString = [](const std::string& str) -> std::wstring {
            if (str.empty())
                return L"";
            int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), nullptr, 0);
            std::wstring wstrTo(size_needed, 0);
            MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstrTo[0], size_needed);
            return wstrTo;
        };

        std::wstring s1 = toWString(a.ownerName());
        std::wstring s2 = toWString(b.ownerName());

        DWORD localeId = MAKELCID(MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_SIMPLIFIED), SORT_DEFAULT);
        int result = CompareStringW(localeId, 0, s1.c_str(), -1, s2.c_str(), -1);

        if (result == CSTR_EQUAL)
        {
            return a.accountID() < b.accountID();
        }
        return result == CSTR_LESS_THAN;
#else
        if (a.ownerName() == b.ownerName())
            return a.accountID() < b.accountID();
        return a.ownerName() < b.ownerName();
#endif
    }
};

/**
 * @brief 按账户余额降序比较器
 */
struct MoneyCmp
{
    bool operator()(const Account& a, const Account& b) const
    {
        if (a.balance() == b.balance())
            return a.accountID() < b.accountID();
        return a.balance() > b.balance();
    }
};

/**
 * @brief 按账号升序比较器
 */
struct AccountCmp
{
    bool operator()(const Account& a, const Account& b) const
    {
        return a.accountID() < b.accountID();
    }
};

/**
 * @brief 按开户日期升序比较器
 */
struct DateCmp
{
    bool operator()(const Account& a, const Account& b) const
    {
        if (a.creationDate() != b.creationDate())
            return a.creationDate() < b.creationDate();
        return a.accountID() < b.accountID();
    }
};

/**
 * @brief 账户排序管理类
 */
class AccountSorter
{
public:
    static void sort(BankList& list, SortType type);
    static void sortInteractive(BankList& list, std::istream& in = std::cin, std::ostream& out = std::cout);
};
