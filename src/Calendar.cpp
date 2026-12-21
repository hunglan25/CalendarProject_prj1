#include<iostream>
#include<string>
#include<iomanip>
#include "Calendar.h"
#include "Date.h"

int getFirstDayOfMonth(int month, int year){
    if(month <1 || month > 12 || year <1){
        return -1;
    }
    Date firstDayOfMonth ={1, month, year};
    return getDayOfWeek(firstDayOfMonth); // Lấy thứ trong tuần của ngày đầu tiên của tháng vd 0: chủ nhật,...
}

void displayCalendar(int month, int year){
    if(month < 1 || month > 12 || year < 1){
        std::cout << "Invalid month or year!\n";
        return;
    }

    std::string monthNames[] = {"JANUARY", "FEBRUARY", "MARCH", "APRIL", "MAY", "JUNE",
                            "JULY", "AUGUST", "SEPTEMBER", "OCTOBER", "NOVEMBER", "DECEMBER"};

   std::string title = monthNames[month - 1] + " " + std::to_string(year);
    int padding = (40 - static_cast<int>(title.length())) / 2;
    if (padding > 0) {
    std::cout << std::string(padding, ' ');
    }
std::cout << title << "\n\n";


    int firstDay = getFirstDayOfMonth(month, year);
    int daysInCurrentMonth = daysInMonth(month, year);

    // Display the calendar header
    std::cout << " Sun Mon Tue Wed Thu Fri Sat\n";

    // Print leading spaces for the first week
    for (int i = 0; i < firstDay; ++i) {
        std::cout << "    "; // 4 spaces for alignment
    }

    // Print the days of the month
    for (int day = 1; day <= daysInCurrentMonth; ++day) {
        std::cout << std::setw(4) << day;
        if ((firstDay + day) % 7 == 0) {
            std::cout << "\n"; // New line after Saturday
        }
    }

    if ((firstDay + daysInCurrentMonth) % 7 != 0) {
        std::cout << "\n"; // Final new line if the month does not end on Saturday
    }
}

namespace {

bool hasEventsOnDate(DayNode* eventList, const Date& date) {
    for (DayNode* curr = eventList; curr != nullptr; curr = curr->nextDay) {
        int cmp = compareDate(curr->date, date);
        if (cmp == 0) {
            return curr->firstEvent != nullptr;
        }
        if (cmp > 0) {
            return false;
        }
    }
    return false;
}

} // namespace

void displayCalendarWithEvents(int month, int year, const Date& selectedDate, DayNode* eventList) {
    if (!isValidMonthYear(month, year)) {
        std::cout << "Invalid month or year!\n";
        return;
    }

    const std::string monthNames[] = {
        "JANUARY", "FEBRUARY", "MARCH", "APRIL", "MAY", "JUNE",
        "JULY", "AUGUST", "SEPTEMBER", "OCTOBER", "NOVEMBER", "DECEMBER"
    };

    std::string title = monthNames[month - 1] + " " + std::to_string(year);
    int padding = (50 - static_cast<int>(title.length())) / 2;
    if (padding > 0) {
        std::cout << std::string(padding, ' ');
    }
    std::cout << title << "\n\n";

    int firstDay = getFirstDayOfMonth(month, year);
    int daysInCurrentMonth = daysInMonth(month, year);

    std::cout << "    SUN   MON   TUE   WED   THU   FRI   SAT\n";

    // Canh lề trái 2 dấu cách, mỗi cột rộng 6 ký tự
    std::cout << "  ";
    for (int i = 0; i < firstDay; ++i) {
        std::cout << "      ";
    }

    std::cout << std::setfill(' ');
    for (int day = 1; day <= daysInCurrentMonth; ++day) {
        Date d = {day, month, year};
        bool isSelected = (day == selectedDate.day && month == selectedDate.month && year == selectedDate.year);
        bool hasEvent = hasEventsOnDate(eventList, d);

        std::string cell = isSelected ? ("[" + std::to_string(day) + "]") : std::to_string(day);
        cell += (hasEvent ? "*" : " ");

        std::cout << std::setw(6) << cell;

        if ((firstDay + day) % 7 == 0) {
            std::cout << "\n";
            if (day < daysInCurrentMonth) {
                std::cout << "  ";
            }
        }
    }

    if ((firstDay + daysInCurrentMonth) % 7 != 0) {
        std::cout << "\n";
    }

    std::cout << "\n  [*] Day with events   [dd] Selected date\n";
}

bool isValidMonthYear(int month, int year){
    return (month >= 1 && month <= 12 && year >= 1);
}

bool previousMonth(int &month, int &year){
   
    if(month == 1){
        if(year == 1){
            return false; // Không thể giảm tháng nữa
        }
        else{
            month = 12;
            year--;
            return true;
        }
    }

    else{
        month--;
        return true;
    }
}

void nextMonth(int &month, int &year){
    if(month == 12){
        month =1;
        year++;
    }
    else{
        month++;
    }
}
bool previousYear(int &year){
    if(year == 1){
        return false; // Không thể giảm năm nữa
    
    }
    
    else{
        year--;
        return true;
    }
}

void nextYear(int &year){
    year++;
}


