#pragma once

#include <stdexcept>
#include <string>

/**
 * @brief 银行系统异常基类，继承自 std::runtime_error
 */
class BankException : public std::runtime_error
{
public:
    explicit BankException(const std::string& message);
    virtual ~BankException() noexcept override = default;
};

/**
 * @brief 用户主动取消当前操作时抛出的异常
 */
class OperationCancelledException : public BankException
{
public:
    explicit OperationCancelledException(const std::string& message = "操作已取消");
};

/**
 * @brief 输入格式或参数合法性校验失败异常
 */
class InvalidInputException : public BankException
{
public:
    explicit InvalidInputException(const std::string& message);
};

/**
 * @brief 日期非法异常
 */
class InvalidDateException : public BankException
{
public:
    explicit InvalidDateException(const std::string& message);
};

/**
 * @brief 账户不存在异常
 */
class AccountNotFoundException : public BankException
{
public:
    explicit AccountNotFoundException(const std::string& message);
};

/**
 * @brief 账户重复开户异常
 */
class DuplicateAccountException : public BankException
{
public:
    explicit DuplicateAccountException(const std::string& message);
};

/**
 * @brief 密码校验或权限认证失败异常
 */
class AuthenticationException : public BankException
{
public:
    explicit AuthenticationException(const std::string& message);
};

/**
 * @brief 账户余额不足异常
 */
class InsufficientFundsException : public BankException
{
public:
    explicit InsufficientFundsException(const std::string& message);
};

/**
 * @brief 文件打开或写入失败异常
 */
class FileIOException : public BankException
{
public:
    explicit FileIOException(const std::string& message);
};

/**
 * @brief 数据文件行格式损坏或字段解析失败异常
 */
class DataFormatException : public BankException
{
public:
    explicit DataFormatException(const std::string& message);
};

/**
 * @brief 链表下标越界异常
 */
class IndexOutOfRangeException : public BankException
{
public:
    explicit IndexOutOfRangeException(const std::string& message);
};
