#pragma once

#include "Date.h"
#include <iostream>
#include <string>

/**
 * @brief 控制台安全输入辅助类，统一处理格式校验与退出口令（输入0取消操作）
 */
class InputHelper
{
public:
    static char readChoice(std::istream& in = std::cin,
                           std::ostream& out = std::cout,
                           const std::string& prompt = "请输入你的选择:");

    static std::string readAccountID(std::istream& in = std::cin,
                                     std::ostream& out = std::cout,
                                     const std::string& prompt = "请输入账号（输入0退出当前操作）: ");

    static std::string readName(std::istream& in = std::cin,
                                std::ostream& out = std::cout,
                                const std::string& prompt = "请输入开户人姓名（输入0退出当前操作）: ");

    static std::string readPassword(std::istream& in = std::cin,
                                    std::ostream& out = std::cout,
                                    const std::string& prompt = "请输入密码（输入0退出当前操作）: ");

    static bool readGender(std::istream& in = std::cin,
                           std::ostream& out = std::cout);

    static long long readMoneyInCents(std::istream& in = std::cin,
                                      std::ostream& out = std::cout,
                                      const std::string& prompt = "请输入金额（元，输入0退出当前操作）: ");

    static Date readDate(std::istream& in = std::cin,
                         std::ostream& out = std::cout,
                         const std::string& prompt = "请输入日期（YYYYMMDD，输入0退出当前操作）: ");

    static bool readAccountType(std::istream& in = std::cin,
                                std::ostream& out = std::cout);
};
