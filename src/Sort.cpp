#include "Sort.h"
#include "BankException.h"
#include <string>

void AccountSorter::sort(BankList& list, SortType type)
{
    switch (type)
    {
    case SortType::ByAccountID:
        list.sortWith(AccountCmp{});
        break;
    case SortType::ByName:
        list.sortWith(NameCmp{});
        break;
    case SortType::ByBalance:
        list.sortWith(MoneyCmp{});
        break;
    case SortType::ByDate:
        list.sortWith(DateCmp{});
        break;
    default:
        throw InvalidInputException("无效的排序类型");
    }
}

void AccountSorter::sortInteractive(BankList& list, std::istream& in, std::ostream& out)
{
    if (list.empty())
    {
        out << "当前银行无任何账户信息！\n";
        return;
    }

    out << "欢迎使用排序功能(输入1为账户排序,2为开户人姓名排序,3为金额排序,4为开户日期排序,0为退出排序功能):\n";
    while (true)
    {
        std::string choice;
        if (!std::getline(in, choice))
        {
            return;
        }
        if (choice == "0")
        {
            return;
        }
        if (choice == "1")
        {
            sort(list, SortType::ByAccountID);
            out << list;
            return;
        }
        if (choice == "2")
        {
            sort(list, SortType::ByName);
            out << list;
            return;
        }
        if (choice == "3")
        {
            sort(list, SortType::ByBalance);
            out << list;
            return;
        }
        if (choice == "4")
        {
            sort(list, SortType::ByDate);
            out << list;
            return;
        }
        out << "没有这个选项,请重新输入:\n";
    }
}
