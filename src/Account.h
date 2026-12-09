#pragma once

#include "Date.h"
#include <iostream>
#include <string>

/**
 * @brief 银行账户类，封装账户属性、业务校验、运算符重载与流输入输出
 */
class Account
{
private:
    std::string accountID_;
    std::string ownerName_;
    bool gender_ = true; // true男性，false女性
    std::string password_;
    long long balance_ = 0; // 以分为单位
    Date creationDate_;
    bool isFixed_ = false; // true定期，false活期

    static void validateAccountID(const std::string& accountID);
    static void validateOwnerName(const std::string& ownerName);
    static void validatePassword(const std::string& password);

public:
    Account() = default;

    Account(const std::string& accountID,
            const std::string& ownerName,
            bool gender,
            const std::string& password,
            long long balanceInCents,
            const Date& creationDate,
            bool isFixed);

    const std::string& accountID() const { return accountID_; }
    const std::string& ownerName() const { return ownerName_; }
    bool gender() const { return gender_; }
    long long balance() const { return balance_; }
    double balanceYuan() const { return balance_ / 100.0; }
    const Date& creationDate() const { return creationDate_; }
    bool isFixed() const { return isFixed_; }
    bool isEmpty() const { return accountID_.empty(); }

    void setOwnerName(const std::string& ownerName);
    void setGender(bool gender) { gender_ = gender; }
    void setFixed(bool isFixed) { isFixed_ = isFixed; }

    /**
     * @brief 验证输入密码是否与账户密码一致
     */
    bool verifyPassword(const std::string& pwd) const;

    /**
     * @brief 修改密码，需校验原密码及新密码合法性
     */
    void changePassword(const std::string& oldPwd, const std::string& newPwd);

    /**
     * @brief 存款（金额以分为单位，必须大于0）
     */
    void deposit(long long amountInCents);

    /**
     * @brief 取款（金额以分为单位，必须大于0且不超过当前余额）
     */
    void withdraw(long long amountInCents);

    /**
     * @brief 清零余额（用于销户等场景）
     */
    void clearBalance() { balance_ = 0; }

    /**
     * @brief 将以分为单位的余额精确格式化为元（保留两位小数，无浮点精度损失）
     */
    std::string formatBalance() const;

    /**
     * @brief 转换为文件存储格式字符串
     */
    std::string toStorageString() const;

    /**
     * @brief 从文件存储行解析账户对象，格式错误时抛出 DataFormatException 或 InvalidDateException
     */
    static Account fromStorageString(const std::string& line);

    bool operator==(const Account& other) const;
    bool operator!=(const Account& other) const;
    bool operator<(const Account& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Account& acc);
    friend std::istream& operator>>(std::istream& is, Account& acc);
};
