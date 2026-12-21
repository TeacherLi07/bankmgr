#pragma once

#include "Bank.h"
#include <iostream>
#include <string>

/**
 * @brief 转账结果
 */
struct TransferResult
{
    char fromBankCode = 'a';
    char toBankCode = 'a';
    std::string fromID;
    std::string toID;
    long long amountInCents = 0;
    long long feeInCents = 0;
    long long sourceBalanceAfter = 0;
};

/**
 * @brief 转账服务类，支持同行/跨行转账（跨行 1% 手续费封顶 50 元）并保证异常安全
 */
class TransferService
{
public:
    /**
     * @brief 跨行手续费上限（分）：50.00 元
     */
    static constexpr long long MAX_CROSS_BANK_FEE_CENTS = 5000;

    /**
     * @brief 计算转账手续费（同行 0 元，跨行 1% 封顶 50 元）
     */
    static long long calculateFee(bool isCrossBank, long long amountInCents);

    /**
     * @brief 执行同行或跨行转账（异常安全：校验全部通过后才修改双方余额）
     * @param sourceBank 转出方银行
     * @param targetBank 收款方银行（同行转账时可与 sourceBank 为同一对象）
     * @param fromID 转出账户ID
     * @param password 转出账户密码
     * @param toID 收款账户ID
     * @param amountInCents 转账金额（分，必须大于 0）
     * @return TransferResult 转账详情
     */
    static TransferResult transfer(Bank& sourceBank,
                                   Bank& targetBank,
                                   const std::string& fromID,
                                   const std::string& password,
                                   const std::string& toID,
                                   long long amountInCents);

    /**
     * @brief 交互式执行转账（跨行使用 RAII Bank 对象自动释放资源，并持久化保存）
     */
    static void transferInteractive(Bank& sourceBank,
                                    std::istream& in = std::cin,
                                    std::ostream& out = std::cout);
};
