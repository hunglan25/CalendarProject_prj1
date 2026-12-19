#include "Date.h"
#include <ctime>

bool isLeapYear(int year){
    if(year %400 == 0 || (year %4 ==0 && year %100 !=0)){
        return true;
    }
    return false;
}

int daysInMonth(int month, int year){
    if(year < 1){
        return 0; // Năm không hợp lệ
    }
    switch(month){
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            if(isLeapYear(year)){
                return 29;
            }
            else{
                return 28;
            }
    }

    return 0; // Tháng không hợp lệ
}

bool isValidDate(const Date& date){
    if(date.year<1 || date.day<1 || date.month<1 || date.month>12){
        return false;
    }
    if( date.day > daysInMonth(date.month, date.year)){
        return false;
    }
    return true;
}

long long dateToDays(const Date& date){
    long long y= date.year-1;
    long long days= y*365 + y/4 - y/100 + y/400; // Số ngày từ 01/01/0001 cho đến 31/12/year-1
    for(int i=1; i<date.month; i++){
        days+= daysInMonth(i, date.year);
    }
    days += date.day;
    return days;
}

long long daysBetween(const Date& from, const Date& to){
    return dateToDays(to) - dateToDays(from);
}

int getDayOfWeek (const Date& date){
    int weekday =(dateToDays(date)) %7;
    return weekday; 
    /*
      0: Chủ nhật
      1: Thứ hai
      2: Thứ ba
      3: Thứ tư
      4: Thứ năm
      5: Thứ sáu
      6: Thứ bảy
    */
}
Date getCurrentDate(){
    time_t now = time(nullptr);
    tm* LocalTime = localtime(&now);
    Date currentDate;
    currentDate.day = LocalTime->tm_mday;
    currentDate.month = LocalTime->tm_mon + 1; // tm_mon bắt đầu từ 0 (tháng 1 là 0)
    currentDate.year = LocalTime->tm_year + 1900; // tm_year bắt đầu từ 1900
    return currentDate;
}

int compareDate(const Date& a, const Date& b){
    long long da= dateToDays(a);
    long long db= dateToDays(b);
    if(da > db) return 1;
    else if(da == db) return 0;
    else return -1;
}
