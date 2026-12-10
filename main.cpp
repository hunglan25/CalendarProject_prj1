#include <bits/stdc++.h>
#include <Date.h>
using namespace std;
int main(){
    Date today = getCurrentDate();
    cout<<"\n=========CALENDAR PROJECT=========\n";
    cout<<"Today is: "<<today.day<<"/"<<today.month<<"/"<<today.year<<"\n";

    if(getDayOfWeek(today)==0) cout<<"Today is Sunday\n";
    else if(getDayOfWeek(today)==1) cout<<"Today is Monday\n";
    else if(getDayOfWeek(today)==2) cout<<"Today is Tuesday\n";
    else if(getDayOfWeek(today)==3) cout<<"Today is Wednesday\n";
    else if(getDayOfWeek(today)==4) cout<<"Today is Thursday\n";
    else if(getDayOfWeek(today)==5) cout<<"Today is Friday\n";
    else if(getDayOfWeek(today)==6) cout<<"Today is Saturday\n";

    Date date1;
    cin>> date1.day >> date1.month >> date1.year;
    if(isValidDate(date1)){
        cout<<"Valid date\n";
        cout<<"Leap Year: "<< (isLeapYear(date1.year) ? "Yes" : "No")<<"\n";
        cout<<"Days in month: "<<daysInMonth(date1.month, date1.year)<<"\n";
        cout<<"Date to days: "<< dateToDays(date1)<<"\n";
        cout<<"Days from today: "<< daysBetween(today, date1)<<"\n";
    }
    else{ 
        cout<<"Invalid date\n";
    }
    return 0;
}