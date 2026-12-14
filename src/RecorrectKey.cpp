#include "RecorrectKey.h"
#include "BankException.h"
#include <string>

void PasswordManager::changePasswordInteractive(Bank& bank, std::istream& in, std::ostream& out)
{
    out << "请输入你要修改密码账户的编号: (输入0以退出)\n";
    std::string accountID;
    while (true)
    {
        if (!std::getline(in, accountID) || accountID == "0")
        {
            return;
        }

        try
        {
            Account& acc = bank.getAccount(accountID);

            while (true)
            {
                out << "请输入你的原密码: (输入0以退出)\n";
                std::string oldPwd;
                if (!std::getline(in, oldPwd) || oldPwd == "0")
                {
                    out << "密码修改已取消！\n";
                    return;
                }

                if (!acc.verifyPassword(oldPwd))
                {
                    out << "密码错误，请重新输入！\n";
                    continue;
                }

                while (true)
                {
                    out << "请输入你要修改的新密码: (输入0以退出)\n";
                    std::string newPwd;
                    if (!std::getline(in, newPwd) || newPwd == "0")
                    {
                        out << "密码修改已取消！\n";
                        return;
                    }

                    try
                    {
                        acc.changePassword(oldPwd, newPwd);
                        out << "密码修改成功！\n";
                        return;
                    }
                    catch (const BankException& e)
                    {
                        out << e.what() << "，请重新输入！\n";
                    }
                }
            }
        }
        catch (const AccountNotFoundException&)
        {
            out << "未找到该账户，请重新输入: \n";
        }
    }
}
