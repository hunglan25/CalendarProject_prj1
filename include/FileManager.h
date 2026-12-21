#pragma once
#include <string>
#include "LinkedList.h"

enum class FileStatus {
    Success,
    FileNotFound,
    OpenError,
    FormatError,
    WriteError
};

FileStatus saveToFile(DayNode* head, const std::string& filePath);
FileStatus loadFromFile(DayNode*& head, const std::string& filePath);
