#pragma once

#include "Bank.h"
#include <iostream>

/**
 * @brief 密码修改管理类
 */
class PasswordManager
{
public:
    /**
     * @brief 交互式修改指定银行中账户的密码
     */
    static void changePasswordInteractive(Bank& bank, std::istream& in = std::cin, std::ostream& out = std::cout);
};
