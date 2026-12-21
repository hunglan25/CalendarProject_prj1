#include "UI.h"

#include "Calendar.h"
#include "Date.h"
#include "LinkedList.h"
#include "EventManager.h"
#include "FileManager.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <conio.h>
#include <cctype>
#include <limits>
#include <algorithm>
#include <cstdlib>




void clearScreen(){
    system("cls");
}

void displayHeader(){
    std::cout << "==================================================\n";
    std::cout << "               CALENDAR APPLICATION\n";
    std::cout << "==================================================\n\n";
}

void displayMenu() {
    std::cout << "--------------------------------------------------\n";
    std::cout << " [A] Prev Month   [D] Next Month\n";
    std::cout << " [W] Prev Year    [S] Next Year\n";
    std::cout << " [G] Go to Date   [T] Today\n";
    std::cout << " [N] Add Event    [V] View Events by Date\n";
    std::cout << " [Q] Exit\n";
    std::cout << "==================================================\n";
}

void displayStatusMessage(const std::string& message) {
    if (!message.empty()) {
        std::cout << "\n [STATUS] " << message << "\n";
    }
}

void handleGoToDate(Date& selectedDate, int& currentMonth, int& currentYear, std::string& statusMsg) {
    Date inputDate{};
    std::cout << "\nEnter date (dd mm yyyy): ";
    if (!(std::cin >> inputDate.day >> inputDate.month >> inputDate.year)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        statusMsg = "Invalid input! Please enter numbers.";
        return;
    }

    if (!isValidDate(inputDate)) {
        statusMsg = "Invalid date!";
        return;
    }

    selectedDate = inputDate;
    currentMonth = inputDate.month;
    currentYear = inputDate.year;
    statusMsg = "Moved to " + std::to_string(inputDate.day) + "/" +
                std::to_string(inputDate.month) + "/" + std::to_string(inputDate.year) + ".";
}

bool handleAddEvent(DayNode*& eventList, const Date& today, std::string& statusMsg) {
    Date eventDate{};
    Time startTime{};
    std::string content;

    std::cout << "\nEnter date (dd mm yyyy): ";
    if (!(std::cin >> eventDate.day >> eventDate.month >> eventDate.year)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        statusMsg = "Invalid input! Please enter numbers for date.";
        return false;
    }

    std::cout << "Enter start time (hh mm): ";
    if (!(std::cin >> startTime.hour >> startTime.minute)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        statusMsg = "Invalid input! Please enter numbers for time.";
        return false;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Enter event content: ";
    std::getline(std::cin, content);

    EventStatus status = addEvent(eventList, eventDate, startTime, content, today);
    switch (status) {
        case EventStatus::Success:
            statusMsg = "Event added successfully!";
            return true;
        case EventStatus::InvalidDate:
            statusMsg = "Invalid date!";
            return false;
        case EventStatus::InvalidTime:
            statusMsg = "Invalid time! (Must be 00:00 - 23:59)";
            return false;
        case EventStatus::EmptyContent:
            statusMsg = "Event content cannot be empty!";
            return false;
        case EventStatus::TooFarInPast:
            statusMsg = "Cannot add event more than 1 year (365 days) in the past!";
            return false;
        case EventStatus::TooFarInFuture:
            statusMsg = "Cannot add event more than 3 years (1095 days) in the future!";
            return false;
        default:
            statusMsg = "Failed to add event.";
            return false;
    }
}

void handleViewEvents(DayNode* eventList, const Date& today, std::string& statusMsg) {
    Date viewDate{};
    std::cout << "\nEnter date to view events (dd mm yyyy): ";
    if (!(std::cin >> viewDate.day >> viewDate.month >> viewDate.year)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        statusMsg = "Invalid input! Please enter numbers for date.";
        return;
    }

    std::cout << "\n";
    EventStatus status = showEventsByDate(eventList, viewDate, today);
    if (status == EventStatus::InvalidDate) {
        statusMsg = "Invalid date!";
        return;
    }
    if (status == EventStatus::OutOfViewRange) {
        statusMsg = "Can only view events within +/- 1 year (365 days) from today!";
        return;
    }

    statusMsg.clear();
    std::cout << "\nPress any key to continue...";
    int ch = _getch();
    if (ch == 0 || ch == 224) {
        _getch(); // Bỏ qua byte thứ 2 nếu người dùng nhấn phím mũi tên/chức năng
    }
}

void runApplication(DayNode*& eventList, const std::string& dataFilePath, bool canAutoSave) {
    Date today = getCurrentDate();
    Date selectedDate = today;
    int currentMonth = today.month;
    int currentYear = today.year;
    std::string statusMsg;

    if (!canAutoSave) {
        statusMsg = "Warning: Auto-save disabled to protect existing data file.";
    }

    while (true) {
        today = getCurrentDate();
        int expired = removeExpiredEvents(eventList, today);
        if (expired > 0 && canAutoSave) {
            saveToFile(eventList, dataFilePath);
        }

        clearScreen();
        displayHeader();
        displayCalendarWithEvents(currentMonth, currentYear, selectedDate, eventList);

        std::cout << "--------------------------------------------------\n";
        EventStatus viewStatus = showEventsByDate(eventList, selectedDate, today);
        if (viewStatus == EventStatus::OutOfViewRange) {
            std::cout << "Selected date is outside +/- 1 year view range.\n";
        }

        displayMenu();
        displayStatusMessage(statusMsg);
        statusMsg.clear();

        std::cout << "Press a key: ";
        int rawKey = _getch();
        char key = '\0';

        // Hỗ trợ cả phím mũi tên (2 byte trên Windows) và phím chữ A/D/W/S
        if (rawKey == 0 || rawKey == 224) {
            int arrow = _getch();
            if (arrow == 75) key = 'A';      // Left Arrow  -> Prev Month
            else if (arrow == 77) key = 'D'; // Right Arrow -> Next Month
            else if (arrow == 72) key = 'W'; // Up Arrow    -> Prev Year
            else if (arrow == 80) key = 'S'; // Down Arrow  -> Next Year
        } else {
            key = static_cast<char>(std::toupper(static_cast<unsigned char>(rawKey)));
        }

        switch (key) {
            case 'A':
                if (!previousMonth(currentMonth, currentYear)) {
                    statusMsg = "Cannot go before January 1!";
                }
                break;
            case 'D':
                nextMonth(currentMonth, currentYear);
                break;
            case 'W':
                if (!previousYear(currentYear)) {
                    statusMsg = "Cannot go before Year 1!";
                }
                break;
            case 'S':
                nextYear(currentYear);
                break;
            case 'G':
                handleGoToDate(selectedDate, currentMonth, currentYear, statusMsg);
                break;
            case 'T':
                selectedDate = today;
                currentMonth = today.month;
                currentYear = today.year;
                statusMsg = "Returned to today.";
                break;
            case 'N':
                if (handleAddEvent(eventList, today, statusMsg)) {
                    if (canAutoSave) {
                        if (saveToFile(eventList, dataFilePath) != FileStatus::Success) {
                            statusMsg += " (Warning: Failed to save to file!)";
                        }
                    } else {
                        statusMsg += " (Not saved: auto-save is disabled)";
                    }
                }
                break;
            case 'V':
                handleViewEvents(eventList, today, statusMsg);
                break;
            case 'Q':
                return;
            default:
                statusMsg = "Invalid key! Please use the keys shown in the menu.";
                break;
        }
    }
}
