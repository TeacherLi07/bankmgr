#pragma once

#include "Account.h"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

/**
 * @brief 手动实现的单向链表容器类，显式实现 Rule of Five 资源管理
 */
class BankList
{
private:
    struct Node
    {
        Account data;
        Node* next = nullptr;

        Node() = default;
        explicit Node(const Account& acc, Node* nxt = nullptr)
            : data(acc), next(nxt)
        {
        }
    };

    Node* head_ = nullptr; // 哨兵头结点
    size_t size_ = 0;

    void ensureHead();
    void copyNodesFrom(const BankList& other);

public:
    BankList();
    ~BankList();

    BankList(const BankList& other);
    BankList& operator=(const BankList& other);

    BankList(BankList&& other) noexcept;
    BankList& operator=(BankList&& other) noexcept;

    void swap(BankList& other) noexcept;

    bool empty() const;
    size_t size() const { return size_; }

    /**
     * @brief 清空所有数据节点（保留哨兵头结点）
     */
    void clear();

    /**
     * @brief 在链表尾部追加账户
     */
    void append(const Account& acc);

    /**
     * @brief 按账号删除账户，未找到时抛出 AccountNotFoundException
     */
    void removeById(const std::string& accountID);

    /**
     * @brief 按账号查找账户（未找到返回 nullptr）
     */
    Account* findById(const std::string& accountID);
    const Account* findById(const std::string& accountID) const;

    /**
     * @brief 按姓名/开户日期筛选账户
     */
    std::vector<Account> findByName(const std::string& ownerName) const;
    std::vector<Account> findByDate(const Date& date) const;

    /**
     * @brief 使用给定比较器对链表内账户进行排序
     */
    template <typename Compare>
    void sortWith(Compare comp)
    {
        if (head_ == nullptr || size_ < 2)
        {
            return;
        }
        std::vector<Account> items;
        items.reserve(size_);
        for (Node* cur = head_->next; cur != nullptr; cur = cur->next)
        {
            items.push_back(cur->data);
        }
        std::sort(items.begin(), items.end(), comp);
        Node* cur = head_->next;
        for (const auto& acc : items)
        {
            cur->data = acc;
            cur = cur->next;
        }
    }

    Account& operator[](size_t index);
    const Account& operator[](size_t index) const;

    BankList& operator+=(const Account& acc);

    bool operator==(const BankList& other) const;
    bool operator!=(const BankList& other) const;

    /**
     * @brief 以文件存储格式将所有账户逐行写入输出流
     */
    void writeStorage(std::ostream& os) const;

    friend std::ostream& operator<<(std::ostream& os, const BankList& list);
    friend std::istream& operator>>(std::istream& is, BankList& list);
};
