#pragma once
#include <string>
#include "Date.h"
#include "LinkedList.h"

void enableAnsiColors();
void clearScreen();
void displayHeader();
void displayMenu();
void displayStatusMessage(const std::string& message);

void handleGoToDate(Date& selectedDate, int& currentMonth, int& currentYear, std::string& statusMsg);
bool handleAddEvent(DayNode*& eventList, const Date& today, std::string& statusMsg);
void handleViewEvents(DayNode* eventList, const Date& today, std::string& statusMsg);

void runApplication(DayNode*& eventList, const std::string& dataFilePath, bool canAutoSave);

bool handleEditEvent(DayNode*& eventList, const Date& selectedDate, const Date& today, std::string& statusMsg);
bool handleRemoveEvent(DayNode*& eventList, const Date& selectedDate, const Date& today, std::string& statusMsg);
