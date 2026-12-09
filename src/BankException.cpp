#include "BankException.h"

BankException::BankException(const std::string& message)
    : std::runtime_error(message)
{
}

OperationCancelledException::OperationCancelledException(const std::string& message)
    : BankException(message)
{
}

InvalidInputException::InvalidInputException(const std::string& message)
    : BankException(message)
{
}

InvalidDateException::InvalidDateException(const std::string& message)
    : BankException(message)
{
}

AccountNotFoundException::AccountNotFoundException(const std::string& message)
    : BankException(message)
{
}

DuplicateAccountException::DuplicateAccountException(const std::string& message)
    : BankException(message)
{
}

AuthenticationException::AuthenticationException(const std::string& message)
    : BankException(message)
{
}

InsufficientFundsException::InsufficientFundsException(const std::string& message)
    : BankException(message)
{
}

FileIOException::FileIOException(const std::string& message)
    : BankException(message)
{
}

DataFormatException::DataFormatException(const std::string& message)
    : BankException(message)
{
}

IndexOutOfRangeException::IndexOutOfRangeException(const std::string& message)
    : BankException(message)
{
}
