#include <iostream>
#include <string>
#include <conio.h>
#include "Date.h"
#include "LinkedList.h"
#include "EventManager.h"
#include "FileManager.h"
#include "UI.h"

int main() {
    const std::string dataFilePath = "data/events.txt";
    DayNode* eventList = nullptr;
    Date today = getCurrentDate();

    FileStatus loadStatus = loadFromFile(eventList, dataFilePath);
    bool canAutoSave = true;

    if (loadStatus == FileStatus::FormatError || loadStatus == FileStatus::OpenError) {
        std::cout << "[WARNING] Data file '" << dataFilePath
                  << "' is corrupted or cannot be opened!\n";
        std::cout << "Auto-save is disabled to protect your existing file.\n";
        std::cout << "Press any key to continue with an empty event list...";
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            _getch();
        }
        canAutoSave = false;
    }

    int expiredCount = removeExpiredEvents(eventList, today);
    if (expiredCount > 0 && canAutoSave) {
        saveToFile(eventList, dataFilePath);
    }

    runApplication(eventList, dataFilePath, canAutoSave);

    clearList(eventList);
    return 0;
}
