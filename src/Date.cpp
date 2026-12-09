#include "Date.h"
#include "BankException.h"
#include <format>
#include <utility>

Date::Date(int year, int month, int day)
{
    setDate(year, month, day);
}

void Date::advanceOneDay()
{
    day_++;
    if (day_ > daysInMonth(year_, month_))
    {
        day_ = 1;
        month_++;
        if (month_ > 12)
        {
            month_ = 1;
            year_++;
        }
    }
}

void Date::setDate(int year, int month, int day)
{
    if (!isValid(year, month, day))
    {
        throw InvalidDateException(
            std::format("非法日期: {}-{:02}-{:02}", year, month, day));
    }
    year_ = year;
    month_ = month;
    day_ = day;
}

std::string Date::toString() const
{
    return std::format("{}-{:02}-{:02}", year_, month_, day_);
}

std::string Date::toCompactString() const
{
    return std::format("{}{:02}{:02}", year_, month_, day_);
}

bool Date::isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int Date::daysInMonth(int year, int month)
{
    if (month < 1 || month > 12)
        return 0;
    const int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int dim = days[month];
    if (month == 2 && isLeapYear(year))
        dim++;
    return dim;
}

bool Date::isValid(int year, int month, int day)
{
    if (year < 1900 || year > 2500 || month < 1 || month > 12 || day < 1)
        return false;
    return day <= daysInMonth(year, month);
}

Date Date::parse(const std::string& str)
{
    int y = 0, m = 0, d = 0;
    try
    {
        if (str.length() == 8)
        {
            for (char ch : str)
            {
                if (ch < '0' || ch > '9')
                    throw InvalidDateException("日期包含非数字字符: " + str);
            }
            y = std::stoi(str.substr(0, 4));
            m = std::stoi(str.substr(4, 2));
            d = std::stoi(str.substr(6, 2));
        }
        else if (str.length() == 10 && str[4] == '-' && str[7] == '-')
        {
            for (size_t i = 0; i < str.length(); ++i)
            {
                if (i == 4 || i == 7)
                    continue;
                if (str[i] < '0' || str[i] > '9')
                    throw InvalidDateException("日期包含非数字字符: " + str);
            }
            y = std::stoi(str.substr(0, 4));
            m = std::stoi(str.substr(5, 2));
            d = std::stoi(str.substr(8, 2));
        }
        else
        {
            throw InvalidDateException("日期格式错误(应为YYYYMMDD或YYYY-MM-DD): " + str);
        }
    }
    catch (const InvalidDateException&)
    {
        throw;
    }
    catch (...)
    {
        throw InvalidDateException("日期解析失败: " + str);
    }

    return Date(y, m, d);
}

Date& Date::operator++()
{
    advanceOneDay();
    return *this;
}

Date Date::operator++(int)
{
    Date temp = *this;
    advanceOneDay();
    return temp;
}

bool Date::operator==(const Date& other) const
{
    return year_ == other.year_ && month_ == other.month_ && day_ == other.day_;
}

bool Date::operator!=(const Date& other) const
{
    return !(*this == other);
}

bool Date::operator<(const Date& other) const
{
    if (year_ != other.year_)
        return year_ < other.year_;
    if (month_ != other.month_)
        return month_ < other.month_;
    return day_ < other.day_;
}

bool Date::operator<=(const Date& other) const
{
    return *this < other || *this == other;
}

bool Date::operator>(const Date& other) const
{
    return other < *this;
}

bool Date::operator>=(const Date& other) const
{
    return !(*this < other);
}

int Date::operator-(const Date& other) const
{
    Date d1 = *this;
    Date d2 = other;
    if (d1 == d2)
        return 0;

    int sign = 1;
    if (d1 < d2)
    {
        std::swap(d1, d2);
        sign = -1;
    }

    int days = 0;
    while (d2 != d1)
    {
        ++d2;
        ++days;
    }
    return days * sign;
}

std::ostream& operator<<(std::ostream& os, const Date& d)
{
    os << d.toString();
    return os;
}

std::istream& operator>>(std::istream& is, Date& d)
{
    std::string token;
    if (!(is >> token))
    {
        return is;
    }
    d = Date::parse(token);
    return is;
}
