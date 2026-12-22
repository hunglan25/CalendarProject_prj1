#include "UI.h"

#include "Calendar.h"
#include "Date.h"
#include "LinkedList.h"
#include "EventManager.h"
#include "FileManager.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <iostream>
#include <iomanip>
#include <string>
#include <conio.h>
#include <cctype>
#include <limits>
#include <algorithm>
#include <cstdlib>

namespace {
constexpr const char* CLR_RESET  = "\033[0m";
constexpr const char* CLR_CYAN   = "\033[1;36m";
constexpr const char* CLR_GREEN  = "\033[1;32m";
constexpr const char* CLR_YELLOW = "\033[1;33m";
constexpr const char* CLR_RED    = "\033[1;31m";
constexpr const char* CLR_DIM    = "\033[90m";
} // namespace

void enableAnsiColors() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}

void clearScreen() {
    system("cls");
}

void displayHeader() {
    std::cout << CLR_CYAN
              << "==================================================\n"
              << "               CALENDAR APPLICATION\n"
              << "==================================================\n\n"
              << CLR_RESET;
}

void displayMenu() {
    std::cout << CLR_DIM << "--------------------------------------------------\n" << CLR_RESET;
    std::cout << " " << CLR_CYAN << "[A]" << CLR_RESET << " Prev Month   " << CLR_CYAN << "[D]" << CLR_RESET << " Next Month\n";
    std::cout << " " << CLR_CYAN << "[W]" << CLR_RESET << " Prev Year    " << CLR_CYAN << "[S]" << CLR_RESET << " Next Year\n";
    std::cout << " " << CLR_CYAN << "[G]" << CLR_RESET << " Go to Date   " << CLR_CYAN << "[T]" << CLR_RESET << " Today\n";
    std::cout << " " << CLR_CYAN << "[N]" << CLR_RESET << " Add Event    " << CLR_CYAN << "[V]" << CLR_RESET << " View Events by Date\n";
    std::cout << " " << CLR_CYAN << "[E]" << CLR_RESET << " Edit Event   " << CLR_CYAN << "[R]" << CLR_RESET << " Remove Event\n";
    std::cout << " " << CLR_RED  << "[Q]" << CLR_RESET << " Exit\n";
    std::cout << CLR_CYAN << "==================================================\n" << CLR_RESET;
}

void displayStatusMessage(const std::string& message) {
    if (message.empty()) return;

    const char* color = CLR_GREEN;
    if (message.find("Warning") != std::string::npos ||
        message.find("Cancelled") != std::string::npos ||
        message.find("cancelled") != std::string::npos ||
        message.find("No events") != std::string::npos) {
        color = CLR_YELLOW;
    } else if (message.find("Invalid") != std::string::npos ||
               message.find("Cannot") != std::string::npos ||
               message.find("Failed") != std::string::npos ||
               message.find("not found") != std::string::npos ||
               message.find("Can only") != std::string::npos) {
        color = CLR_RED;
    }

    std::cout << "\n " << color << "[STATUS] " << message << CLR_RESET << "\n";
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
    enableAnsiColors();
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
            case 'E':
                if (handleEditEvent(eventList, selectedDate, today, statusMsg)) {
                    if (canAutoSave) {
                        if (saveToFile(eventList, dataFilePath) != FileStatus::Success) {
                            statusMsg += " (Warning: Failed to save to file!)";
                        }
                    } else {
                        statusMsg += " (Not saved: auto-save is disabled)";
                    }
                }
                break;
            case 'R':
                if (handleRemoveEvent(eventList, selectedDate, today, statusMsg)) {
                    if (canAutoSave) {
                        if (saveToFile(eventList, dataFilePath) != FileStatus::Success) {
                            statusMsg += " (Warning: Failed to save to file!)";
                        }
                    } else {
                        statusMsg += " (Not saved: auto-save is disabled)";
                    }
                }
                break;
            case 'Q':
                return;
            default:
                statusMsg = "Invalid key! Please use the keys shown in the menu.";
                break;
        }
    }
}

namespace {

bool readTargetDate(const Date& selectedDate, Date& outDate, std::string& statusMsg) {
    std::cout << "\nUse selected date ("
              << std::setfill('0') << std::setw(2) << selectedDate.day << "/"
              << std::setw(2) << selectedDate.month << "/"
              << std::setw(4) << selectedDate.year << std::setfill(' ')
              << ")? [Y/N]: ";
    int raw = _getch();
    if (raw == 0 || raw == 224) {
        _getch();
        statusMsg = "Cancelled.";
        return false;
    }
    char ans = static_cast<char>(std::toupper(static_cast<unsigned char>(raw)));
    std::cout << ans << "\n";

    if (ans == 'Y') {
        outDate = selectedDate;
        return true;
    }
    if (ans == 'N') {
        std::cout << "Enter date (dd mm yyyy): ";
        if (!(std::cin >> outDate.day >> outDate.month >> outDate.year)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            statusMsg = "Invalid input! Please enter numbers for date.";
            return false;
        }
        if (!isValidDate(outDate)) {
            statusMsg = "Invalid date!";
            return false;
        }
        return true;
    }

    statusMsg = "Cancelled.";
    return false;
}

} // namespace

bool handleEditEvent(DayNode*& eventList, const Date& selectedDate, const Date& today, std::string& statusMsg) {
    Date targetDate{};
    if (!readTargetDate(selectedDate, targetDate, statusMsg)) {
        return false;
    }

    if (!isWithinViewRange(targetDate, today)) {
        statusMsg = "Can only edit events within +/- 1 year (365 days) from today!";
        return false;
    }

    DayNode* day = findDay(eventList, targetDate);
    if (day == nullptr || day->firstEvent == nullptr) {
        statusMsg = "No events to edit on this date.";
        return false;
    }

    std::cout << "\n";
    showEventsByDate(eventList, targetDate, today);

    int eventIndex = 0;
    std::cout << "\nEnter event number to edit (1 - " << countEventsOnDay(day) << "): ";
    if (!(std::cin >> eventIndex)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        statusMsg = "Invalid input! Please enter a number.";
        return false;
    }
    if (eventIndex < 1 || eventIndex > countEventsOnDay(day)) {
        statusMsg = "Event number not found!";
        return false;
    }

    Time newTime{};
    std::cout << "Enter new start time (hh mm): ";
    if (!(std::cin >> newTime.hour >> newTime.minute)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        statusMsg = "Invalid input! Please enter numbers for time.";
        return false;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string newContent;
    std::cout << "Enter new event content: ";
    std::getline(std::cin, newContent);

    EventStatus status = editEvent(eventList, targetDate, eventIndex, newTime, newContent);
    switch (status) {
        case EventStatus::Success:
            statusMsg = "Event updated successfully!";
            return true;
        case EventStatus::InvalidTime:
            statusMsg = "Invalid time! (Must be 00:00 - 23:59)";
            return false;
        case EventStatus::EmptyContent:
            statusMsg = "Event content cannot be empty!";
            return false;
        case EventStatus::NotFound:
            statusMsg = "Event not found!";
            return false;
        default:
            statusMsg = "Failed to edit event.";
            return false;
    }
}

bool handleRemoveEvent(DayNode*& eventList, const Date& selectedDate, const Date& today, std::string& statusMsg) {
    Date targetDate{};
    if (!readTargetDate(selectedDate, targetDate, statusMsg)) {
        return false;
    }

    if (!isWithinViewRange(targetDate, today)) {
        statusMsg = "Can only remove events within +/- 1 year (365 days) from today!";
        return false;
    }

    DayNode* day = findDay(eventList, targetDate);
    if (day == nullptr || day->firstEvent == nullptr) {
        statusMsg = "No events to remove on this date.";
        return false;
    }

    std::cout << "\n";
    showEventsByDate(eventList, targetDate, today);

    int eventIndex = 0;
    std::cout << "\nEnter event number to remove (1 - " << countEventsOnDay(day) << "): ";
    if (!(std::cin >> eventIndex)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        statusMsg = "Invalid input! Please enter a number.";
        return false;
    }
    if (eventIndex < 1 || eventIndex > countEventsOnDay(day)) {
        statusMsg = "Event number not found!";
        return false;
    }

    std::cout << "Are you sure you want to delete event #" << eventIndex << "? [Y/N]: ";
    int raw = _getch();
    if (raw == 0 || raw == 224) {
        _getch();
        statusMsg = "Deletion cancelled.";
        return false;
    }
    char confirm = static_cast<char>(std::toupper(static_cast<unsigned char>(raw)));
    std::cout << confirm << "\n";

    if (confirm != 'Y') {
        statusMsg = "Deletion cancelled.";
        return false;
    }

    EventStatus status = removeEvent(eventList, targetDate, eventIndex);
    if (status == EventStatus::Success) {
        statusMsg = "Event removed successfully!";
        return true;
    }

    statusMsg = "Failed to remove event.";
    return false;
}
