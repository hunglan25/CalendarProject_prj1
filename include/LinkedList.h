#pragma once
#include <string>
#include "Date.h"

struct Time{
    int hour;
    int minute;
};
struct EventNode {
    Time startTime;
    std::string content;
    EventNode *next;
};
struct DayNode {
    Date date;
    EventNode* firstEvent;
    DayNode* nextDay;
};

bool isValidTime(const Time&  t);
int compareTime(const Time& a, const Time& b); 
bool isBlankString(const std::string& content);

EventNode* createEventNode(const Time& startTime, const std::string& content);
DayNode* createDayNode(const Date& date);
DayNode* findDay( DayNode* head, const Date& date);
DayNode* findOrInsertDay(DayNode*& head, const Date& date); 

bool insertEvent(DayNode*& head, const Date& date, const Time& startTime, const std::string& content);

void clearEventsOfDay(DayNode* day);
bool deleteEvent (DayNode*& head, const Date& date, int eventIndex);
bool deleteDay(DayNode*& head, const Date& date);
void clearList(DayNode*& head);
int countDays(DayNode* head);
int countEventsOnDay(DayNode* day);
