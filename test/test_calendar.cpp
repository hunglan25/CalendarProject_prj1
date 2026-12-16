#include <bits/stdc++.h>
#include "Calendar.h"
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
    check("TC01", "First Day of January 2026", getFirstDayOfMonth(1, 2026) == 4); // Thursday
    check("TC02", "First Day of February 2026", getFirstDayOfMonth(2, 2026) == 0); // Sunday
    check("TC03", "First Day of March 2026", getFirstDayOfMonth(3, 2026) == 0); // Sunday
    check("TC04", "First Day of April 2026", getFirstDayOfMonth(4, 2026) == 3); // Wednesday
    check("TC05", "First Day of May 2026", getFirstDayOfMonth(5, 2026) == 5); // Friday
    check("TC06", "First Day of June 2026", getFirstDayOfMonth(6, 2026) == 1); // Monday
    check("TC07", "First Day of July 2026", getFirstDayOfMonth(7, 2026) == 3); // Wednesday
    check("TC08", "First Day of August 2026", getFirstDayOfMonth(8, 2026) == 6); // Saturday
    check("TC09", "First Day of September 2026", getFirstDayOfMonth(9, 2026) == 2); // Tuesday
    check("TC10", "First Day of October 2026", getFirstDayOfMonth(10, 2026) == 4); // Thursday
    check("TC11", "First Day of November 2026", getFirstDayOfMonth(11, 2026) == 0); // Sunday
    check("TC12", "First Day of December 2026", getFirstDayOfMonth(12, 2026) == 2); // Tuesday  
    check("TC13", "Invalid Month 13", getFirstDayOfMonth(13, 2026) == -1); // Invalid month 
    check("TC14", "Invalid Month 0", getFirstDayOfMonth(0, 2026) == -1); // Invalid month
    check("TC15", "Invalid Month -1", getFirstDayOfMonth(-1, 2026) == -1); // Invalid month
    check("TC16", "Invalid Year 0", getFirstDayOfMonth(1, 0) == -1); // Invalid year
    check("TC17", "Invalid Year -1", getFirstDayOfMonth(1, -1) == -1); // Invalid year
    check("TC18", "Invalid Month and Year", getFirstDayOfMonth(13, -1) == -1); // Invalid month and year
    check("TC19", "Invalid Month and Year", getFirstDayOfMonth(0, 0) == -1); // Invalid month and year
    check("TC20", "Invalid Month and Year", getFirstDayOfMonth(-1, -1) == -1); // Invalid month and year
    check("TC21", "Invalid Month and Year", getFirstDayOfMonth(13, 0) == -1); // Invalid month and year
    check("TC22", "First Day of January 2024", getFirstDayOfMonth(1, 2024) == 1); // Monday 
    check("TC23", "First Day of February 2024", getFirstDayOfMonth(2, 2024) == 4); // Thursday
    check("TC24", "First Day of March 2024", getFirstDayOfMonth(3, 2024) == 5); // Friday
    check("TC25", "First Day of April 2024", getFirstDayOfMonth(4, 2024) == 1); // Monday
    check("TC26", "First Day of May 2024", getFirstDayOfMonth(5, 2024) == 3); // Wednesday
    check("TC27", "First Day of June 2024", getFirstDayOfMonth(6, 2024) == 6); // Saturday
    check("TC28", "First Day of July 2024", getFirstDayOfMonth(7, 2024) == 1); // Monday
    check("TC29", "First Day of August 2024", getFirstDayOfMonth(8, 2024) == 4); // Thursday
    check("TC30", "First Day of September 2024", getFirstDayOfMonth(9, 2024) == 0); // Sunday
    check("TC31", "First Day of October 2024", getFirstDayOfMonth(10, 2024) == 2); // Tuesday
    check("TC32", "First Day of November 2024", getFirstDayOfMonth(11, 2024) == 5); // Friday
    check("TC33", "First Day of December 2024", getFirstDayOfMonth(12, 2024) == 0); // Sunday

   
    cout<<"==========SUMMARY==========\n";
    cout<<"Total Test Cases: "<<passed+failed<<"\n";
    cout<<"Passed: "<<passed<<"\n";
    cout<<"Failed: "<<failed<<"\n"<<"\n";

    displayCalendar(2,1967);
    return failed;
}