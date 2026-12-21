#include "transfer_accounts.h"
#include "BankException.h"
#include "input.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <format>

static std::string formatCentsLocal(long long cents)
{
    bool negative = cents < 0;
    long long absCents = negative ? -cents : cents;
    long long yuan = absCents / 100;
    long long fen = absCents % 100;
    return negative ? std::format("-{}.{:02}", yuan, fen)
                    : std::format("{}.{:02}", yuan, fen);
}

static char readTargetBankCode(std::istream& in, std::ostream& out)
{
    while (true)
    {
        char ch = InputHelper::readChoice(
            in, out, "请输入收款方所在银行代码 (a,b,c,d,e，输入0退出):");
        if (ch == '0')
        {
            throw OperationCancelledException();
        }
        char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        if (lower >= 'a' && lower <= 'e')
        {
            return lower;
        }
        out << "请输入正确的银行代码 (a,b,c,d,e)！\n";
    }
}

long long TransferService::calculateFee(bool isCrossBank, long long amountInCents)
{
    if (amountInCents <= 0)
    {
        throw InvalidInputException("转账金额必须大于0");
    }
    if (!isCrossBank)
    {
        return 0;
    }
    long long fee = std::llround(amountInCents * 0.01);
    return std::min(fee, MAX_CROSS_BANK_FEE_CENTS);
}

TransferResult TransferService::transfer(Bank& sourceBank,
                                         Bank& targetBank,
                                         const std::string& fromID,
                                         const std::string& password,
                                         const std::string& toID,
                                         long long amountInCents)
{
    if (amountInCents <= 0)
    {
        throw InvalidInputException("转账金额必须大于0");
    }

    const bool isCrossBank = (sourceBank.bankCode() != targetBank.bankCode());
    if (!isCrossBank && fromID == toID)
    {
        throw InvalidInputException("不能转账给自己");
    }

    // 先查找并校验双方账户与密码，再扣款与入账，确保异常安全
    Account& source = sourceBank.getAccount(fromID);
    Account& target = targetBank.getAccount(toID);

    if (!source.verifyPassword(password))
    {
        throw AuthenticationException("密码错误！");
    }

    const long long fee = calculateFee(isCrossBank, amountInCents);
    const long long totalDebit = amountInCents + fee;
    if (source.balance() < totalDebit)
    {
        throw InsufficientFundsException(
            std::format("余额不足！当前余额: {} 元，需要: {} 元（含手续费 {} 元）",
                        source.formatBalance(),
                        formatCentsLocal(totalDebit),
                        formatCentsLocal(fee)));
    }

    source.withdraw(totalDebit);
    target.deposit(amountInCents);

    return TransferResult{
        sourceBank.bankCode(),
        targetBank.bankCode(),
        fromID,
        toID,
        amountInCents,
        fee,
        source.balance()
    };
}

void TransferService::transferInteractive(Bank& sourceBank, std::istream& in, std::ostream& out)
{
    std::string fromID = InputHelper::readAccountID(in, out, "请输入要转出的账户ID（输入0退出）: ");
    const Account& sourceAcc = sourceBank.getAccount(fromID);

    std::string password = InputHelper::readPassword(in, out, "请输入账户密码（输入0退出）: ");
    if (!sourceAcc.verifyPassword(password))
    {
        throw AuthenticationException("密码错误！");
    }

    char targetBankCode = readTargetBankCode(in, out);
    std::string toID = InputHelper::readAccountID(in, out, "请输入收款方账户ID（输入0退出）: ");

    if (targetBankCode == sourceBank.bankCode() && toID == fromID)
    {
        throw InvalidInputException("不能转账给自己");
    }

    TransferResult result;
    if (targetBankCode == sourceBank.bankCode())
    {
        // 先校验收款方存在再提示输入金额
        (void)sourceBank.getAccount(toID);
        long long amountInCents = InputHelper::readMoneyInCents(
            in, out, "请输入转账金额（元，输入0退出）: ");

        result = transfer(sourceBank, sourceBank, fromID, password, toID, amountInCents);
        try
        {
            sourceBank.save();
        }
        catch (...)
        {
            // 保存失败时回滚内存余额，保证状态一致
            sourceBank.getAccount(toID).withdraw(result.amountInCents);
            sourceBank.getAccount(fromID).deposit(result.amountInCents + result.feeInCents);
            throw;
        }
    }
    else
    {
        // RAII 管理跨行目标银行，析构时自动释放链表内存
        Bank targetBank(targetBankCode);
        targetBank.load();
        (void)targetBank.getAccount(toID);

        long long amountInCents = InputHelper::readMoneyInCents(
            in, out, "请输入转账金额（元，输入0退出）: ");

        result = transfer(sourceBank, targetBank, fromID, password, toID, amountInCents);
        try
        {
            targetBank.save();
            sourceBank.save();
        }
        catch (...)
        {
            targetBank.getAccount(toID).withdraw(result.amountInCents);
            sourceBank.getAccount(fromID).deposit(result.amountInCents + result.feeInCents);
            throw;
        }
    }

    out << "\n转账成功！\n";
    out << "转出银行: " << result.fromBankCode << " -> 收款银行: " << result.toBankCode << '\n';
    out << "转账金额: " << formatCentsLocal(result.amountInCents) << " 元\n";
    if (result.feeInCents > 0)
    {
        out << "手续费: " << formatCentsLocal(result.feeInCents) << " 元\n";
    }
    out << "\n转账方账户信息:\n";
    out << sourceBank.getAccount(fromID);
}
