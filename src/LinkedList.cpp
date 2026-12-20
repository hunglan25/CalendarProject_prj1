#include <iostream>
#include <cctype> 
#include <string>
#include "LinkedList.h"


bool isValidTime(const Time& t){
    if((t.hour>=0 && t.hour<=23)&& (t.minute>=0 && t.minute<=59)) return true;
    return false;
}

int compareTime(const Time& a, const Time& b){
    int timea= a.hour*60 + a.minute;
    int timeb= b.hour*60 + b.minute;
    if(timea > timeb) return 1;
    else if(timea == timeb) return 0;
    else return -1;
}

bool isBlankString(const std::string& content) {
    for (unsigned char c : content) { // Ép sang unsigned char để tránh lỗi với std::isspace
        if (!std::isspace(c)) {
            return false;
        }
    }
    return true;
}


EventNode* createEventNode(const Time& startTime, const std::string& content){
    EventNode* newEventNode = new EventNode{startTime, content, nullptr};
    return newEventNode;
}

DayNode* createDayNode(const Date& date){
    DayNode* newDayNode = new DayNode{date, nullptr, nullptr};
    return newDayNode;
}

DayNode* findDay( DayNode* head, const Date& date){
    for(DayNode* curr = head; curr!=nullptr; curr= curr->nextDay){
        if(compareDate(curr->date, date)==0) return curr;
        if(compareDate(curr->date,date)>0) return nullptr;
    }
    return nullptr;
}

DayNode* findOrInsertDay(DayNode*& head, const Date& date){

if(head== nullptr || compareDate(date, head->date)<0){
    DayNode* newDayNode = new DayNode{date,nullptr,head};
    head = newDayNode;
    return newDayNode;
}
else if(compareDate(date, head->date)==0) return head;
else{
    DayNode* curr=head;
    while((curr->nextDay != nullptr ) && compareDate(date, curr->nextDay->date)>0){
            curr = curr->nextDay;
    }
    if(curr->nextDay != nullptr && compareDate(date, curr->nextDay->date)==0) return curr->nextDay;
    else {
        DayNode* newDayNode2 = new DayNode{date,nullptr, curr->nextDay};
        curr->nextDay = newDayNode2;
        return newDayNode2;
    }
}

}

bool insertEvent(DayNode*& head, const Date& date, const Time& startTime, const std::string& content){
    if(!isValidDate(date) || !isValidTime(startTime)) return false;
    DayNode* day = findOrInsertDay(head, date);
    EventNode* newEventNode = createEventNode(startTime, content);
    if(day->firstEvent == nullptr || compareTime(startTime, day->firstEvent->startTime)<0){
        newEventNode->next= day->firstEvent;
        day->firstEvent = newEventNode;
        
    }
    
    else{
        EventNode* curr;
        for( curr = day->firstEvent; curr->next!= nullptr && compareTime(startTime, curr->next->startTime)>=0; curr = curr->next){
        }
        newEventNode->next = curr->next;
        curr->next = newEventNode;

    }
    return true;
}

void clearEventsOfDay(DayNode* day){
    if(day == nullptr) return;
    while(day->firstEvent!= nullptr){
        EventNode* temp= day->firstEvent;
        day->firstEvent= temp->next;
        delete temp;
    }
}

bool deleteDay (DayNode*& head, const Date& date){
    if(head== nullptr) return false;

DayNode* curr=head;
if(compareDate(head->date, date)== 0 ){
    head= head->nextDay;
    clearEventsOfDay(curr);
    delete curr;
    return true;
}

while( curr->nextDay!= nullptr &&  compareDate(curr->nextDay->date, date)!=0){
    curr= curr->nextDay;
}
if(curr->nextDay == nullptr) return false;
DayNode* temp= curr->nextDay;
curr->nextDay= temp->nextDay;
clearEventsOfDay(temp);
delete temp;
return true;
}

bool deleteEvent (DayNode*& head, const Date& date, int eventIndex){
    DayNode* day = findDay(head, date);
    if(day==nullptr || eventIndex<1 || eventIndex> countEventsOnDay(day)) return false;
    EventNode* curr= day->firstEvent;
    EventNode* temp;


    if(eventIndex == 1){
        temp= day->firstEvent;
        day->firstEvent = temp->next;
        delete temp;
    }

    else{
        for(int i=1;i<eventIndex;i++){
            temp= curr;
            curr= curr->next;
        }

        temp->next = curr->next;
        delete curr;
    }

    if(day->firstEvent == nullptr) {
        deleteDay(head, date);
    }
return true;
}

void clearList(DayNode*& head){
    DayNode* curr= head;
   while(curr!=nullptr){
    DayNode* temp= curr;
    curr= curr->nextDay;
    clearEventsOfDay(temp);
    delete(temp);
   }
   head= nullptr;
}

int countDays(DayNode* head){
    if(head==nullptr) return 0;
    int count=0;
    for(DayNode* curr=head; curr!=nullptr;curr= curr->nextDay){
        count++;
    }
    return count;

}
int countEventsOnDay(DayNode* day){
    if(day== nullptr || day->firstEvent== nullptr) return 0;
    int count=0;
    for(EventNode* curr= day->firstEvent; curr!=nullptr; curr= curr->next){
        count++;
    }
    return count;
}






