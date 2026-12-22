#pragma once 
#include<string>
#include "LinkedList.h"

constexpr long long MAX_PAST_DAYS = 365;     // 1 năm quá khứ
constexpr long long MAX_VIEW_FUTURE_DAYS = 365; // 1 năm tra cứu tương lai
constexpr long long MAX_FUTURE_DAYS = 1095;  // 3 năm tạo sự kiện tương lai
enum class EventStatus {
    Success,
    InvalidDate,
    InvalidTime,
    EmptyContent,
    TooFarInPast,
    TooFarInFuture,
    OutOfViewRange,
    NotFound
};

EventStatus addEvent(DayNode*& head, const Date& eventDate, const Time& startTime, const std::string& content,
                     const Date& today);

bool isWithinViewRange(const Date& eventDate, const Date& today);
EventStatus showEventsByDate(DayNode* head, const Date& date, const Date& today);
void showTodayEvents(DayNode* head, const Date& today);

int removeExpiredEvents(DayNode*& head, const Date& today);
                     
EventStatus editEvent(DayNode*& head, const Date& date, int eventIndex,
                      const Time& newStartTime, const std::string& newContent);

EventStatus removeEvent(DayNode*& head, const Date& date, int eventIndex);