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

constexpr const char* CLR_RESET   = "\033[0m";
constexpr const char* CLR_BOLD    = "\033[1m";
constexpr const char* CLR_CYAN    = "\033[1;36m";
constexpr const char* CLR_GREEN   = "\033[1;32m";
constexpr const char* CLR_MAGENTA = "\033[1;35m";
constexpr const char* CLR_RED     = "\033[31m";
constexpr const char* CLR_YELLOW  = "\033[33m";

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
    std::cout << CLR_CYAN << title << CLR_RESET << "\n\n";

    int firstDay = getFirstDayOfMonth(month, year);
    int daysInCurrentMonth = daysInMonth(month, year);

    std::cout << "    " << CLR_RED << "SUN" << CLR_RESET
              << "   " << CLR_BOLD << "MON   TUE   WED   THU   FRI" << CLR_RESET
              << "   " << CLR_YELLOW << "SAT" << CLR_RESET << "\n";

    // Canh lề trái 2 dấu cách, mỗi cột rộng 6 ký tự (tính padding trước khi gắn mã màu ANSI)
    std::cout << "  ";
    for (int i = 0; i < firstDay; ++i) {
        std::cout << "      ";
    }

    for (int day = 1; day <= daysInCurrentMonth; ++day) {
        Date d = {day, month, year};
        int col = (firstDay + day - 1) % 7;
        bool isSelected = (day == selectedDate.day && month == selectedDate.month && year == selectedDate.year);
        bool hasEvent = hasEventsOnDate(eventList, d);

        std::string dayText = isSelected ? ("[" + std::to_string(day) + "]") : std::to_string(day);
        int visibleLen = static_cast<int>(dayText.length()) + 1; // +1 cho '*' hoặc ' '
        int pad = 6 - visibleLen;
        if (pad > 0) {
            std::cout << std::string(pad, ' ');
        }

        if (isSelected) {
            std::cout << CLR_GREEN << dayText << CLR_RESET;
        } else if (col == 0) {
            std::cout << CLR_RED << dayText << CLR_RESET;
        } else if (col == 6) {
            std::cout << CLR_YELLOW << dayText << CLR_RESET;
        } else {
            std::cout << dayText;
        }

        if (hasEvent) {
            std::cout << CLR_MAGENTA << "*" << CLR_RESET;
        } else {
            std::cout << " ";
        }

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

    std::cout << "\n  " << CLR_MAGENTA << "[*]" << CLR_RESET << " Day with events   "
              << CLR_GREEN << "[dd]" << CLR_RESET << " Selected date\n";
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


