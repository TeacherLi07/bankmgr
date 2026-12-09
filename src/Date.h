#pragma once

#include <iostream>
#include <string>

/**
 * @brief 日期类，封装年月日并支持日期合法性校验、运算符重载及流输入输出
 */
class Date
{
private:
    int year_ = 1970;
    int month_ = 1;
    int day_ = 1;

    void advanceOneDay();

public:
    Date() = default;
    Date(int year, int month, int day);

    int year() const { return year_; }
    int month() const { return month_; }
    int day() const { return day_; }

    /**
     * @brief 设置日期并校验合法性，非法时抛出 InvalidDateException
     */
    void setDate(int year, int month, int day);

    /**
     * @brief 格式化为 YYYY-MM-DD 字符串
     */
    std::string toString() const;

    /**
     * @brief 格式化为 YYYYMMDD 紧凑字符串（用于文件存储）
     */
    std::string toCompactString() const;

    static bool isLeapYear(int year);
    static int daysInMonth(int year, int month);
    static bool isValid(int year, int month, int day);

    /**
     * @brief 从 YYYYMMDD 或 YYYY-MM-DD 格式字符串解析日期，非法则抛出 InvalidDateException
     */
    static Date parse(const std::string& str);

    Date& operator++();
    Date operator++(int);

    bool operator==(const Date& other) const;
    bool operator!=(const Date& other) const;
    bool operator<(const Date& other) const;
    bool operator<=(const Date& other) const;
    bool operator>(const Date& other) const;
    bool operator>=(const Date& other) const;

    /**
     * @brief 计算两个日期相差的天数（this - other）
     */
    int operator-(const Date& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Date& d);
    friend std::istream& operator>>(std::istream& is, Date& d);
};
