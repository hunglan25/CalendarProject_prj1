#include <iostream>
#include <limits>
#include "Date.h"
#include "Calendar.h"
using namespace std;
int main(){
    Date today = getCurrentDate();
    int currentMonth = today.month;
    int currentYear = today.year;

    while(true){
        cout << "\n========================================\n";
        cout << "           CALENDAR APPLICATION\n";
        cout << "========================================\n\n";
        displayCalendar(currentMonth, currentYear);
       
        cout << "\n========================================\n";
        cout << " [1] Previous Month\n";
        cout << " [2] Next Month\n";
        cout << " [3] Previous Year\n";
        cout << " [4] Next Year\n";
        cout << " [5] Go to Month/Year\n";
        cout << " [6] Today\n";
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

        if(choice == 1){
            if(!previousMonth(currentMonth, currentYear)){
                cout<<"Cannot go before January 1!\n";
            }
        }

        else if(choice == 2){
            nextMonth(currentMonth, currentYear);
        }

        else if(choice == 3){
            if(!previousYear(currentYear)){
                cout<<"Cannot go before Year 1!\n";
            }
        }

        else if(choice == 4){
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
        else if(choice== 6){
            currentMonth = today.month;
            currentYear = today.year;
        }
        else if(choice == 0){
            break;
        }
        else{
            cout<<" Invalid choice. Please try again!\n";
        }

    }

    return 0;
}