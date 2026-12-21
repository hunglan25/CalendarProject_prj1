#pragma once
#include "Date.h"
#include "LinkedList.h"

int getFirstDayOfMonth(int month, int year);

void displayCalendar(int month, int year);
void displayCalendarWithEvents(int month, int year, const Date& selectedDate, DayNode* eventList);

bool isValidMonthYear(int month, int year);
bool previousMonth(int &month, int &year);
void nextMonth(int &month, int &year);
bool previousYear(int &year);
void nextYear(int &year);