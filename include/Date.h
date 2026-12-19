#pragma once
struct Date{
    int day;
    int month;
    int year;
};
bool isLeapYear(int year); // kiem tra nam nhuan
int daysInMonth(int month, int year);   // so ngay trong thang  
bool isValidDate(const Date& date);     // kiem tra ngay hop le
long long dateToDays(const Date& date); // Chuyển ngày sang số từ 01/01/0001
long long daysBetween(const Date& from, const Date& to); // Tính số ngày trong khoảng giữa 2 ngày
int getDayOfWeek (const Date& date); // Lấy thứ trong tuần của ngày
Date getCurrentDate(); // Lấy ngày hiện tại

int compareDate( const Date& a, const Date& b);