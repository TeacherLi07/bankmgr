#pragma once

#include "Bank.h"
#include <iostream>

/**
 * @brief 账户基础业务操作类（开户、销户、查询、存款、取款）
 */
class AccountService
{
public:
    static void openAccount(Bank& bank, std::istream& in = std::cin, std::ostream& out = std::cout);
    static void closeAccount(Bank& bank, std::istream& in = std::cin, std::ostream& out = std::cout);
    static void queryAccount(const Bank& bank, std::istream& in = std::cin, std::ostream& out = std::cout);
    static void deposit(Bank& bank, std::istream& in = std::cin, std::ostream& out = std::cout);
    static void withdraw(Bank& bank, std::istream& in = std::cin, std::ostream& out = std::cout);
};
