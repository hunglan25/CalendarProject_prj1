#include <iostream>
#include <iomanip>
#include <string>
#include "LinkedList.h"
#include "EventManager.h"


EventStatus addEvent(DayNode*& head, const Date& eventDate,
     const Time& startTime, const std::string& content, const Date& today){
        if(!isValidDate(eventDate)) return EventStatus::InvalidDate;
        if(!isValidTime(startTime)) return EventStatus::InvalidTime;
        if(isBlankString(content)) return EventStatus::EmptyContent;
        
        long long diff = daysBetween(today, eventDate);
        if(diff<-MAX_PAST_DAYS) return EventStatus::TooFarInPast;
        if(diff>MAX_FUTURE_DAYS) return EventStatus::TooFarInFuture;
        insertEvent(head, eventDate, startTime, content);
        return EventStatus::Success;
     }



bool isWithinViewRange(const Date& eventDate, const Date& today) {
    long long d = daysBetween(today, eventDate);
    return (-MAX_PAST_DAYS <= d && d <= MAX_VIEW_FUTURE_DAYS);
}

EventStatus showEventsByDate(DayNode* head, const Date& date, const Date& today) {
    if (!isValidDate(date)) return EventStatus::InvalidDate;
    if (!isWithinViewRange(date, today)) return EventStatus::OutOfViewRange;

    DayNode* eventDay = findDay(head, date);
    if (eventDay == nullptr || eventDay->firstEvent == nullptr) {
        std::cout << "No events for "
                  << std::setfill('0') << std::setw(2) << date.day << "/"
                  << std::setw(2) << date.month << "/"
                  << std::setw(4) << date.year << ".\n"
                  << std::setfill(' ');
        return EventStatus::Success;
    }

    std::cout << "Events on "
              << std::setfill('0') << std::setw(2) << date.day << "/"
              << std::setw(2) << date.month << "/"
              << std::setw(4) << date.year << ":\n";

    int index = 1;
    EventNode* event = eventDay->firstEvent;
    while (event != nullptr) {
        std::cout << " " << index << ". "
                  << std::setfill('0') << std::setw(2) << event->startTime.hour << ":"
                  << std::setw(2) << event->startTime.minute
                  << std::setfill(' ') << " - " << event->content << "\n";
        event = event->next;
        index++;
    }

    std::cout << std::setfill(' ');
    return EventStatus::Success;
}

void showTodayEvents(DayNode* head, const Date& today) {
    showEventsByDate(head, today, today);
}

int removeExpiredEvents(DayNode*& head, const Date& today){
    int removeDays =0;
    while(head!= nullptr && daysBetween(today, head->date)< -MAX_PAST_DAYS){
        DayNode* temp = head;
        head= head->nextDay;
        clearEventsOfDay(temp);
        delete temp;
        removeDays++;
    }
    return removeDays;
}

EventStatus removeEvent(DayNode*& head, const Date& date, int eventIndex){
    if(!isValidDate(date)) return EventStatus::InvalidDate;
    if(deleteEvent(head, date, eventIndex)){
        return EventStatus::Success;
    }

    return EventStatus::NotFound;

}
EventStatus editEvent(DayNode*& head, const Date& date, int eventIndex,
    const Time& newStartTime, const std::string& newContent){
    if(!isValidDate(date)) return EventStatus::InvalidDate;
    if(!isValidTime(newStartTime)) return EventStatus::InvalidTime;
    if(isBlankString(newContent)) return EventStatus::EmptyContent;

    DayNode* day = findDay(head, date);
    if(day == nullptr || eventIndex <1 || eventIndex > countEventsOnDay(day)) return EventStatus::NotFound;
    deleteEvent(head, date, eventIndex);
    insertEvent(head, date, newStartTime, newContent);
    return EventStatus::Success;

}

                     