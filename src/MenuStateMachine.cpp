#include "MenuStateMachine.h"
#include "BankException.h"
#include "RecorrectKey.h"
#include "Sort.h"
#include "input.h"
#include "interest.h"
#include "open.h"
#include "transfer_accounts.h"
#include <cctype>

void BankSelectState::showMenu(const AppContext& ctx) const
{
    ctx.out << "\n请选择你需要操作的账户所在的银行代码: a, b, c, d, e\n"
            << "若想要退出请输入 0\n";
}

std::unique_ptr<MenuState> BankSelectState::handle(AppContext& ctx)
{
    char choice = InputHelper::readChoice(ctx.in, ctx.out, "请输入银行代码:");
    if (choice == '0')
    {
        return nullptr;
    }

    char code = static_cast<char>(std::tolower(static_cast<unsigned char>(choice)));
    if (code < 'a' || code > 'e')
    {
        ctx.out << "请输入正确的银行编号 (a-e)！\n";
        return std::make_unique<BankSelectState>();
    }

    auto bank = std::make_unique<Bank>(code);
    try
    {
        bank->load();
    }
    catch (const DataFormatException& e)
    {
        ctx.out << "警告：" << e.what() << "，尝试跳过损坏行继续加载...\n";
        bank->loadFromFile(Bank::getResourcePath(bank->filename()), false);
    }
    catch (const FileIOException& e)
    {
        ctx.out << "加载银行数据失败：" << e.what() << "\n";
        return std::make_unique<BankSelectState>();
    }

    ctx.currentBankCode = code;
    ctx.currentBank = std::move(bank);
    ctx.out << "成功进入银行 " << code << " 的账户管理系统！（当前共 "
            << ctx.currentBank->accounts().size() << " 个账户）\n";
    return std::make_unique<BankMainMenuState>();
}

void BankMainMenuState::showMenu(const AppContext& ctx) const
{
    ctx.out << "\n======== 银行 " << ctx.currentBankCode << " 主菜单 ========\n"
            << "A. 查询账户\n"
            << "B. 开户\n"
            << "C. 销户\n"
            << "D. 修改账户密码\n"
            << "E. 账户排序\n"
            << "F. 存款\n"
            << "G. 取款\n"
            << "H. 转账\n"
            << "I. 计算利息\n"
            << "J. 退出该银行\n"
            << "=============================\n";
}

std::unique_ptr<MenuState> BankMainMenuState::handle(AppContext& ctx)
{
    char choice = InputHelper::readChoice(ctx.in, ctx.out, "请输入你要进行的操作代号:");
    char op = static_cast<char>(std::toupper(static_cast<unsigned char>(choice)));

    switch (op)
    {
    case 'A':
        return std::make_unique<QueryState>();
    case 'B':
        return std::make_unique<OpenAccountState>();
    case 'C':
        return std::make_unique<CloseAccountState>();
    case 'D':
        return std::make_unique<ChangePasswordState>();
    case 'E':
        return std::make_unique<SortAccountsState>();
    case 'F':
        return std::make_unique<DepositState>();
    case 'G':
        return std::make_unique<WithdrawState>();
    case 'H':
        return std::make_unique<TransferState>();
    case 'I':
        return std::make_unique<InterestState>();
    case 'J':
        ctx.currentBank.reset();
        ctx.currentBankCode = '\0';
        ctx.out << "已退出当前银行。\n";
        return std::make_unique<BankSelectState>();
    default:
        ctx.out << "请输入正确的操作代号 (A-J)！\n";
        return std::make_unique<BankMainMenuState>();
    }
}

void QueryState::showMenu(const AppContext& ctx) const
{
    ctx.out << "\n--- 查询账户 ---\n";
}

std::unique_ptr<MenuState> QueryState::handle(AppContext& ctx)
{
    AccountService::queryAccount(*ctx.currentBank, ctx.in, ctx.out);
    return std::make_unique<BankMainMenuState>();
}

void OpenAccountState::showMenu(const AppContext& ctx) const
{
    ctx.out << "\n--- 开户 ---\n";
}

std::unique_ptr<MenuState> OpenAccountState::handle(AppContext& ctx)
{
    AccountService::openAccount(*ctx.currentBank, ctx.in, ctx.out);
    ctx.currentBank->save();
    return std::make_unique<BankMainMenuState>();
}

void CloseAccountState::showMenu(const AppContext& ctx) const
{
    ctx.out << "\n--- 销户 ---\n";
}

std::unique_ptr<MenuState> CloseAccountState::handle(AppContext& ctx)
{
    AccountService::closeAccount(*ctx.currentBank, ctx.in, ctx.out);
    ctx.currentBank->save();
    return std::make_unique<BankMainMenuState>();
}

void ChangePasswordState::showMenu(const AppContext& ctx) const
{
    ctx.out << "\n--- 修改账户密码 ---\n";
}

std::unique_ptr<MenuState> ChangePasswordState::handle(AppContext& ctx)
{
    PasswordManager::changePasswordInteractive(*ctx.currentBank, ctx.in, ctx.out);
    ctx.currentBank->save();
    return std::make_unique<BankMainMenuState>();
}

void SortAccountsState::showMenu(const AppContext& ctx) const
{
    ctx.out << "\n--- 账户排序 ---\n";
}

std::unique_ptr<MenuState> SortAccountsState::handle(AppContext& ctx)
{
    AccountSorter::sortInteractive(ctx.currentBank->accounts(), ctx.in, ctx.out);
    return std::make_unique<BankMainMenuState>();
}

void DepositState::showMenu(const AppContext& ctx) const
{
    ctx.out << "\n--- 存款 ---\n";
}

std::unique_ptr<MenuState> DepositState::handle(AppContext& ctx)
{
    AccountService::deposit(*ctx.currentBank, ctx.in, ctx.out);
    ctx.currentBank->save();
    return std::make_unique<BankMainMenuState>();
}

void WithdrawState::showMenu(const AppContext& ctx) const
{
    ctx.out << "\n--- 取款 ---\n";
}

std::unique_ptr<MenuState> WithdrawState::handle(AppContext& ctx)
{
    AccountService::withdraw(*ctx.currentBank, ctx.in, ctx.out);
    ctx.currentBank->save();
    return std::make_unique<BankMainMenuState>();
}

void TransferState::showMenu(const AppContext& ctx) const
{
    ctx.out << "\n--- 转账 ---\n";
}

std::unique_ptr<MenuState> TransferState::handle(AppContext& ctx)
{
    TransferService::transferInteractive(*ctx.currentBank, ctx.in, ctx.out);
    return std::make_unique<BankMainMenuState>();
}

void InterestState::showMenu(const AppContext& ctx) const
{
    ctx.out << "\n--- 计算利息 ---\n";
}

std::unique_ptr<MenuState> InterestState::handle(AppContext& ctx)
{
    InterestService::calculateInteractive(*ctx.currentBank, ctx.in, ctx.out);
    return std::make_unique<BankMainMenuState>();
}

BankApp::BankApp(std::istream& in, std::ostream& out)
    : ctx_(in, out), state_(std::make_unique<BankSelectState>())
{
}

void BankApp::run()
{
    ctx_.out << "欢迎登录梅依哥诗人---银行管理系统\n";

    while (state_ != nullptr)
    {
        try
        {
            state_->showMenu(ctx_);
            state_ = state_->handle(ctx_);
        }
        catch (const OperationCancelledException& e)
        {
            ctx_.out << e.what() << '\n';
            if (!ctx_.in || !ctx_.currentBank)
            {
                break;
            }
            state_ = std::make_unique<BankMainMenuState>();
        }
        catch (const BankException& e)
        {
            ctx_.out << "操作失败：" << e.what() << '\n';
            if (!ctx_.in)
            {
                break;
            }
            if (ctx_.currentBank)
            {
                state_ = std::make_unique<BankMainMenuState>();
            }
            else
            {
                state_ = std::make_unique<BankSelectState>();
            }
        }
        catch (const std::exception& e)
        {
            ctx_.out << "系统异常：" << e.what() << '\n';
            if (!ctx_.in)
            {
                break;
            }
            if (ctx_.currentBank)
            {
                state_ = std::make_unique<BankMainMenuState>();
            }
            else
            {
                state_ = std::make_unique<BankSelectState>();
            }
        }
    }

    ctx_.out << "感谢使用，再见！\n";
}
