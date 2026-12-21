#pragma once

#include "Bank.h"
#include <iostream>
#include <memory>

/**
 * @brief 应用上下文，持有当前选中的银行及输入输出流
 */
class AppContext
{
public:
    char currentBankCode = '\0';
    std::unique_ptr<Bank> currentBank;
    std::istream& in;
    std::ostream& out;

    AppContext(std::istream& input = std::cin, std::ostream& output = std::cout)
        : in(input), out(output)
    {
    }
};

/**
 * @brief 菜单状态抽象基类（状态模式）
 */
class MenuState
{
public:
    virtual ~MenuState() = default;

    /**
     * @brief 展示当前状态的菜单或提示头
     */
    virtual void showMenu(const AppContext& ctx) const = 0;

    /**
     * @brief 处理当前状态的用户操作，返回下一个状态；返回 nullptr 表示退出程序
     */
    virtual std::unique_ptr<MenuState> handle(AppContext& ctx) = 0;
};

class BankSelectState : public MenuState
{
public:
    void showMenu(const AppContext& ctx) const override;
    std::unique_ptr<MenuState> handle(AppContext& ctx) override;
};

class BankMainMenuState : public MenuState
{
public:
    void showMenu(const AppContext& ctx) const override;
    std::unique_ptr<MenuState> handle(AppContext& ctx) override;
};

class QueryState : public MenuState
{
public:
    void showMenu(const AppContext& ctx) const override;
    std::unique_ptr<MenuState> handle(AppContext& ctx) override;
};

class OpenAccountState : public MenuState
{
public:
    void showMenu(const AppContext& ctx) const override;
    std::unique_ptr<MenuState> handle(AppContext& ctx) override;
};

class CloseAccountState : public MenuState
{
public:
    void showMenu(const AppContext& ctx) const override;
    std::unique_ptr<MenuState> handle(AppContext& ctx) override;
};

class ChangePasswordState : public MenuState
{
public:
    void showMenu(const AppContext& ctx) const override;
    std::unique_ptr<MenuState> handle(AppContext& ctx) override;
};

class SortAccountsState : public MenuState
{
public:
    void showMenu(const AppContext& ctx) const override;
    std::unique_ptr<MenuState> handle(AppContext& ctx) override;
};

class DepositState : public MenuState
{
public:
    void showMenu(const AppContext& ctx) const override;
    std::unique_ptr<MenuState> handle(AppContext& ctx) override;
};

class WithdrawState : public MenuState
{
public:
    void showMenu(const AppContext& ctx) const override;
    std::unique_ptr<MenuState> handle(AppContext& ctx) override;
};

class TransferState : public MenuState
{
public:
    void showMenu(const AppContext& ctx) const override;
    std::unique_ptr<MenuState> handle(AppContext& ctx) override;
};

class InterestState : public MenuState
{
public:
    void showMenu(const AppContext& ctx) const override;
    std::unique_ptr<MenuState> handle(AppContext& ctx) override;
};

/**
 * @brief 银行管理系统状态机驱动器，集中捕获并处理业务异常
 */
class BankApp
{
private:
    AppContext ctx_;
    std::unique_ptr<MenuState> state_;

public:
    explicit BankApp(std::istream& in = std::cin, std::ostream& out = std::cout);

    void run();
};
