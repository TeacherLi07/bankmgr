#pragma once

#include "Bank.h"
#include <iostream>
#include <string>

/**
 * @brief 利息计算结果
 */
struct InterestResult
{
    std::string accountID;
    std::string ownerName;
    long long principalInCents = 0;
    long long interestInCents = 0;
    long long totalInCents = 0;
    int depositDays = 0;
    int depositYears = 0;
    Date creationDate;
    Date maturityDate;
    bool isFixed = false;
};

/**
 * @brief 利息计算服务类，修复原活期/定期分支串扰、日期近似计算及精度截断问题
 */
class InterestService
{
public:
    /**
     * @brief 将以分为单位的金额精确格式化为元（保留两位小数）
     */
    static std::string formatCents(long long cents);

    /**
     * @brief 计算指定账户到到期日的利息与本息合计
     * @param account 目标账户
     * @param maturityDate 存款到期日期（必须晚于开户日期）
     * @return InterestResult 利息计算详情
     */
    static InterestResult calculate(const Account& account, const Date& maturityDate);

    /**
     * @brief 交互式计算指定银行中某账户的利息
     */
    static void calculateInteractive(const Bank& bank,
                                     std::istream& in = std::cin,
                                     std::ostream& out = std::cout);
};
