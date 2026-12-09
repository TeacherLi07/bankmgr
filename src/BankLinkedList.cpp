#include "BankLinkedList.h"
#include "BankException.h"
#include <format>
#include <utility>

void BankList::ensureHead()
{
    if (head_ == nullptr)
    {
        head_ = new Node();
    }
}

void BankList::copyNodesFrom(const BankList& other)
{
    ensureHead();
    if (other.head_ == nullptr)
    {
        return;
    }

    Node* tail = head_;
    for (Node* cur = other.head_->next; cur != nullptr; cur = cur->next)
    {
        Node* newNode = new Node(cur->data);
        tail->next = newNode;
        tail = newNode;
        size_++;
    }
}

BankList::BankList()
    : head_(new Node()), size_(0)
{
}

BankList::~BankList()
{
    Node* cur = head_;
    while (cur != nullptr)
    {
        Node* next = cur->next;
        delete cur;
        cur = next;
    }
    head_ = nullptr;
    size_ = 0;
}

BankList::BankList(const BankList& other)
    : head_(new Node()), size_(0)
{
    copyNodesFrom(other);
}

BankList& BankList::operator=(const BankList& other)
{
    if (this != &other)
    {
        BankList temp(other);
        swap(temp);
    }
    return *this;
}

BankList::BankList(BankList&& other) noexcept
    : head_(other.head_), size_(other.size_)
{
    other.head_ = nullptr;
    other.size_ = 0;
}

BankList& BankList::operator=(BankList&& other) noexcept
{
    if (this != &other)
    {
        clear();
        delete head_;
        head_ = other.head_;
        size_ = other.size_;
        other.head_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

void BankList::swap(BankList& other) noexcept
{
    std::swap(head_, other.head_);
    std::swap(size_, other.size_);
}

bool BankList::empty() const
{
    return size_ == 0;
}

void BankList::clear()
{
    if (head_ == nullptr)
    {
        size_ = 0;
        return;
    }
    Node* cur = head_->next;
    while (cur != nullptr)
    {
        Node* next = cur->next;
        delete cur;
        cur = next;
    }
    head_->next = nullptr;
    size_ = 0;
}

void BankList::append(const Account& acc)
{
    ensureHead();
    Node* newNode = new Node(acc);
    Node* tail = head_;
    while (tail->next != nullptr)
    {
        tail = tail->next;
    }
    tail->next = newNode;
    size_++;
}

void BankList::removeById(const std::string& accountID)
{
    if (head_ == nullptr)
    {
        throw AccountNotFoundException("未找到账号: " + accountID);
    }
    Node* prev = head_;
    while (prev->next != nullptr)
    {
        if (prev->next->data.accountID() == accountID)
        {
            Node* target = prev->next;
            prev->next = target->next;
            delete target;
            size_--;
            return;
        }
        prev = prev->next;
    }
    throw AccountNotFoundException("未找到账号: " + accountID);
}

Account* BankList::findById(const std::string& accountID)
{
    if (head_ == nullptr)
    {
        return nullptr;
    }
    for (Node* cur = head_->next; cur != nullptr; cur = cur->next)
    {
        if (cur->data.accountID() == accountID)
        {
            return &cur->data;
        }
    }
    return nullptr;
}

const Account* BankList::findById(const std::string& accountID) const
{
    if (head_ == nullptr)
    {
        return nullptr;
    }
    for (Node* cur = head_->next; cur != nullptr; cur = cur->next)
    {
        if (cur->data.accountID() == accountID)
        {
            return &cur->data;
        }
    }
    return nullptr;
}

std::vector<Account> BankList::findByName(const std::string& ownerName) const
{
    std::vector<Account> results;
    if (head_ == nullptr)
    {
        return results;
    }
    for (Node* cur = head_->next; cur != nullptr; cur = cur->next)
    {
        if (cur->data.ownerName() == ownerName)
        {
            results.push_back(cur->data);
        }
    }
    return results;
}

std::vector<Account> BankList::findByDate(const Date& date) const
{
    std::vector<Account> results;
    if (head_ == nullptr)
    {
        return results;
    }
    for (Node* cur = head_->next; cur != nullptr; cur = cur->next)
    {
        if (cur->data.creationDate() == date)
        {
            results.push_back(cur->data);
        }
    }
    return results;
}

Account& BankList::operator[](size_t index)
{
    if (head_ == nullptr || index >= size_)
    {
        throw IndexOutOfRangeException(
            std::format("链表下标越界: index={}, size={}", index, size_));
    }
    Node* cur = head_->next;
    for (size_t i = 0; i < index; ++i)
    {
        cur = cur->next;
    }
    return cur->data;
}

const Account& BankList::operator[](size_t index) const
{
    if (head_ == nullptr || index >= size_)
    {
        throw IndexOutOfRangeException(
            std::format("链表下标越界: index={}, size={}", index, size_));
    }
    Node* cur = head_->next;
    for (size_t i = 0; i < index; ++i)
    {
        cur = cur->next;
    }
    return cur->data;
}

BankList& BankList::operator+=(const Account& acc)
{
    append(acc);
    return *this;
}

bool BankList::operator==(const BankList& other) const
{
    if (size_ != other.size_)
    {
        return false;
    }
    Node* p1 = (head_ != nullptr) ? head_->next : nullptr;
    Node* p2 = (other.head_ != nullptr) ? other.head_->next : nullptr;
    while (p1 != nullptr && p2 != nullptr)
    {
        if (p1->data != p2->data)
        {
            return false;
        }
        p1 = p1->next;
        p2 = p2->next;
    }
    return p1 == nullptr && p2 == nullptr;
}

bool BankList::operator!=(const BankList& other) const
{
    return !(*this == other);
}

void BankList::writeStorage(std::ostream& os) const
{
    if (head_ == nullptr)
    {
        return;
    }
    for (Node* cur = head_->next; cur != nullptr; cur = cur->next)
    {
        if (!cur->data.isEmpty())
        {
            os << cur->data.toStorageString() << '\n';
        }
    }
}

std::ostream& operator<<(std::ostream& os, const BankList& list)
{
    if (list.empty())
    {
        os << "当前银行无任何账户信息！\n";
        return os;
    }
    for (BankList::Node* cur = list.head_->next; cur != nullptr; cur = cur->next)
    {
        os << "------------------------\n";
        os << cur->data;
    }
    os << "------------------------\n";
    return os;
}

std::istream& operator>>(std::istream& is, BankList& list)
{
    std::string line;
    while (std::getline(is, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (line.empty())
        {
            continue;
        }
        list.append(Account::fromStorageString(line));
    }
    return is;
}
