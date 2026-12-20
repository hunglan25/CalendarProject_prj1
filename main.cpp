#include <iostream>
#include <limits>
#include <string>
#include "Date.h"
#include "Calendar.h"
#include "LinkedList.h"
#include "EventManager.h"
using namespace std;

int main() {
    Date today = getCurrentDate();
    int currentMonth = today.month;
    int currentYear = today.year;
    DayNode* eventList = nullptr;

    while (true) {
        today = getCurrentDate();
        removeExpiredEvents(eventList, today);

        cout << "\n========================================\n";
        cout << "           CALENDAR APPLICATION\n";
        cout << "========================================\n\n";
        displayCalendar(currentMonth, currentYear);

        cout << "----------------------------------------\n";
        showTodayEvents(eventList, today);

        cout << "\n========================================\n";
        cout << " [1] Previous Month\n";
        cout << " [2] Next Month\n";
        cout << " [3] Previous Year\n";
        cout << " [4] Next Year\n";
        cout << " [5] Go to Month/Year\n";
        cout << " [6] Today\n";
        cout << " [7] Add Event\n";
        cout << " [8] View Events by Date\n";
        cout << " [0] Exit\n";
        cout << "========================================\n";
        cout << "Your choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        if (choice == 1) {
            if (!previousMonth(currentMonth, currentYear)) {
                cout << "Cannot go before January 1!\n";
            }
        }
        else if (choice == 2) {
            nextMonth(currentMonth, currentYear);
        }
        else if (choice == 3) {
            if (!previousYear(currentYear)) {
                cout << "Cannot go before Year 1!\n";
            }
        }
        else if (choice == 4) {
            nextYear(currentYear);
        }
        else if (choice == 5) {
            int newMonth, newYear;
            cout << "Enter month and year (e.g. 5 2027): ";
            if (!(cin >> newMonth >> newYear)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Please enter numbers.\n";
            }
            else if (isValidMonthYear(newMonth, newYear)) {
                currentMonth = newMonth;
                currentYear = newYear;
            }
            else {
                cout << "Invalid month or year!\n";
            }
        }
        else if (choice == 6) {
            currentMonth = today.month;
            currentYear = today.year;
        }
        else if (choice == 7) {
            Date eventDate;
            Time startTime;
            string content;

            cout << "Enter date (dd mm yyyy): ";
            if (!(cin >> eventDate.day >> eventDate.month >> eventDate.year)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Please enter numbers.\n";
                continue;
            }

            cout << "Enter start time (hh mm): ";
            if (!(cin >> startTime.hour >> startTime.minute)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Please enter numbers.\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter event content: ";
            getline(cin, content);

            EventStatus status = addEvent(eventList, eventDate, startTime, content, today);
            switch (status) {
                case EventStatus::Success:
                    cout << "Event added successfully!\n";
                    break;
                case EventStatus::InvalidDate:
                    cout << "Invalid date!\n";
                    break;
                case EventStatus::InvalidTime:
                    cout << "Invalid time! (Must be 00:00 - 23:59)\n";
                    break;
                case EventStatus::EmptyContent:
                    cout << "Event content cannot be empty!\n";
                    break;
                case EventStatus::TooFarInPast:
                    cout << "Cannot add event more than 1 year (365 days) in the past!\n";
                    break;
                case EventStatus::TooFarInFuture:
                    cout << "Cannot add event more than 3 years (1095 days) in the future!\n";
                    break;
                default:
                    break;
            }
        }
        else if (choice == 8) {
            Date viewDate;
            cout << "Enter date to view events (dd mm yyyy): ";
            if (!(cin >> viewDate.day >> viewDate.month >> viewDate.year)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Please enter numbers.\n";
                continue;
            }

            EventStatus status = showEventsByDate(eventList, viewDate, today);
            if (status == EventStatus::InvalidDate) {
                cout << "Invalid date!\n";
            }
            else if (status == EventStatus::OutOfViewRange) {
                cout << "Can only view events within +/- 1 year (365 days) from today!\n";
            }
        }
        else if (choice == 0) {
            break;
        }
        else {
            cout << "Invalid choice. Please try again!\n";
        }
    }

    clearList(eventList);
    return 0;
}
