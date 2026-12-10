#include <bits/stdc++.h>
#include "Date.h"
using namespace std;

int passed=0;
int failed=0;

void check(string ID, string testName, bool condition){
    if(condition){
        cout<<ID<<" "<<testName<<" "<<"PASSED"<<"\n";
        passed++;
    }
    else{
        cout<<ID<<" "<<testName<<" "<<"FAILED"<<"\n";
        failed++;
    }
}
int main(){
    check("TC01", "Leap Year 2024", isLeapYear(2024));
    check("TC02", "not Leap Year 2026", !isLeapYear(2026));
    check("TC03", "not Leap Year 1900", !isLeapYear(1900));
    check("TC04", "Leap Year 2000", isLeapYear(2000));
    check("TC05", "not Leap Year 2001", !isLeapYear(2001)); //Test case isLeapYear

    check("TC06", "January 2024", daysInMonth(1, 2024) == 31);
    check("TC07", "February 2024", daysInMonth(2, 2024) == 29);
    check("TC08", "February 2023", daysInMonth(2, 2023) == 28);
    check("TC09", "March 2024", daysInMonth(3, 2024) == 31);
    check("TC10", "April 2024", daysInMonth(4, 2024) == 30);
    check("TC11", "May 2026", daysInMonth(5, 2026) == 31);
    check("TC12", "June 2026", daysInMonth(6, 2026) == 30);
    check("TC13", "July 2026", daysInMonth(7, 2026) == 31);
    check("TC14", "August 2026", daysInMonth(8, 2026) == 31);
    check("TC15", "September 2026", daysInMonth(9, 2026) == 30);
    check("TC16", "October 2026", daysInMonth(10, 2026) == 31);
    check("TC17", "November 2026", daysInMonth(11, 2026) == 30);
    check("TC18", "December 2026", daysInMonth(12, 2026) == 31);
    check("TC19", "Invalid Month 13", daysInMonth(13,   2024) == 0); 
    check("TC20", "Invalid Month 0", daysInMonth(0, 2024) == 0);
    check("TC21", "Invalid Month -1", daysInMonth(-1, 1899) == 0); //Test case daysInMonth

    check("TC22", "Valid Date 29-02-2024", isValidDate({29, 2, 2024}));
    check("TC23", "Invalid Date 29-02-2023", !isValidDate({29, 2, 2023}));
    check("TC24", "Valid Date 31-01-2024", isValidDate({31, 1, 2024}));
    check("TC25", "Invalid Date 31-04-2024", !isValidDate({31, 4, 2024}));
    check("TC26", "Valid Date 30-04-2024", isValidDate({30, 4, 2024}));
    check("TC27", "Invalid Date 32-01-2024", !isValidDate({32, 1, 2024}));
    check("TC28", "Invalid Date 0-01-2024", !isValidDate({0, 1, 2024}));
    check("TC29", "Invalid Date 15-13-2024", !isValidDate({15, 13, 2024}));
    check("TC30", "Invalid Date 15-00-2024", !isValidDate({15, 0, 2024}));
    check("TC31", "Invalid Year 0", !isValidDate({15, 12, 0}));
    check("TC32", "Invalid Year -1", !isValidDate({15, 12, -1})); //Test case isValidDate

    check("TC33", "Date to Days 01-01-0001", dateToDays({1,1,1})==1);
    check("TC34", "Date to Days 31-12-0001", dateToDays({31,12,1})==365);
    check("TC35", "Date to Days 01-01-0004", dateToDays({1,1,4})==1096);
    check("TC36", "Date to Days 29-02-2024", dateToDays({29,2,2024})==738945);  
    check("TC37", "Date to Days 01-03-2024", dateToDays({1,3,2024})==738946); //Test case dateToDays

    check("TC38", "Days Between 01-01-2024 and 31-12-2024", daysBetween({1,1,2024}, {31,12,2024})==365);
    check("TC39", "Days Between 01-01-2024 and 01-01-2025", daysBetween({1,1,2024}, {1,1,2025})==366);
    check("TC40", "Days Between 01-01-2023 and 01-01-2024", daysBetween({1,1,2023}, {1,1,2024})==365);
    check("TC41", "Days Between 01-01-2024 and 01-02-2024", daysBetween({1,1,2024}, {1,2,2024})==31);
    check("TC42", "Days Between 01-02-2024 and 01-03-2024", daysBetween({1,2,2024}, {1,3,2024})==29);
    check("TC43", "Days Between 01-03-2024 and 01-04-2024", daysBetween({1,3,2024}, {1,4,2024})==31); 
    check("TC44", "Days Between 01-05-2024 and 01-04-2024", daysBetween({1,5,2024}, {1,4,2024})==-30);
    check("TC45", "Days Between 01-04-2024 and 01-04-2024", daysBetween({1,4,2024}, {1,4,2024})==0 );//Test case daysBetween

    //Summary
    cout<<"\n========TEST SUMMARY========\n";
    cout<<"PASSED: "<<passed<<"\n";
    cout<<"FAILED: "<<failed<<"\n";
   
    Date currentDate = getCurrentDate();
    cout << "Current Date: " << currentDate.day << "/" << currentDate.month << "/" << currentDate.year << endl;

    return failed;

}
