#pragma once

#include "BankLinkedList.h"
#include <filesystem>
#include <string>

/**
 * @brief 银行管理类，封装单家银行的账户链表及文件持久化操作
 */
class Bank
{
private:
    char bankCode_ = 'a';
    std::string filename_;
    BankList accounts_;

public:
    explicit Bank(char bankCode);
    Bank(char bankCode, const std::string& filename);

    char bankCode() const { return bankCode_; }
    const std::string& filename() const { return filename_; }

    BankList& accounts() { return accounts_; }
    const BankList& accounts() const { return accounts_; }

    /**
     * @brief 从默认 bankdata/<bankCode>.txt 加载账户数据
     */
    void load();

    /**
     * @brief 从指定路径加载账户数据（strong exception guarantee）
     * @param filepath 文件路径
     * @param strict true 时遇到格式错误行抛出 DataFormatException；false 时跳过错误行
     */
    void loadFromFile(const std::filesystem::path& filepath, bool strict = true);

    /**
     * @brief 保存账户数据到默认 bankdata/<bankCode>.txt
     */
    void save() const;

    /**
     * @brief 保存账户数据到指定路径
     */
    void saveToFile(const std::filesystem::path& filepath) const;

    /**
     * @brief 开户：检查账号是否重复后添加到链表
     */
    void addAccount(const Account& acc);

    /**
     * @brief 销户：校验存在性与密码后清零余额并删除账户
     */
    void closeAccount(const std::string& accountID, const std::string& password);

    Account* findAccount(const std::string& accountID);
    const Account* findAccount(const std::string& accountID) const;

    /**
     * @brief 获取指定账号的账户引用，不存在时抛出 AccountNotFoundException
     */
    Account& getAccount(const std::string& accountID);
    const Account& getAccount(const std::string& accountID) const;

    /**
     * @brief 向上查找 bankdata 目录并生成标准化文件路径
     */
    static std::filesystem::path getResourcePath(const std::string& filename);

    /**
     * @brief 校验文件路径是否合法
     */
    static bool isValidPath(const std::filesystem::path& filepath);
};
