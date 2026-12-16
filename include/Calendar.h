#pragma once 


int getFirstDayOfMonth(int month, int year);

void displayCalendar(int month, int year);

bool isValidMonthYear(int month, int year);
bool previousMonth(int &month, int &year);
void nextMonth(int &month, int &year);
bool previousYear(int &year);
void nextYear(int &year);