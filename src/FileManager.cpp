#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cctype>
#include <filesystem>
#include "FileManager.h"

namespace fs = std::filesystem;

namespace {

void stripTrailingCR(std::string& line) {
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
}

bool parseNonNegativeInt(const std::string& s, int& outVal) {
    if (s.empty()) return false;
    long long val = 0;
    for (unsigned char c : s) {
        if (!std::isdigit(c)) return false;
        val = val * 10 + (c - '0');
        if (val > 1000000000LL) return false; // Chặn tràn số
    }
    outVal = static_cast<int>(val);
    return true;
}

bool parseDateLine(const std::string& line, Date& outDate) {
    std::size_t p1 = line.find('/');
    if (p1 == std::string::npos) return false;
    std::size_t p2 = line.find('/', p1 + 1);
    if (p2 == std::string::npos) return false;
    if (line.find('/', p2 + 1) != std::string::npos) return false; // Thừa dấu '/'

    int d = 0, m = 0, y = 0;
    if (!parseNonNegativeInt(line.substr(0, p1), d)) return false;
    if (!parseNonNegativeInt(line.substr(p1 + 1, p2 - p1 - 1), m)) return false;
    if (!parseNonNegativeInt(line.substr(p2 + 1), y)) return false;

    outDate = {d, m, y};
    return isValidDate(outDate);
}

bool parseEventLine(const std::string& line, Time& outTime, std::string& outContent) {
    std::size_t barPos = line.find('|');
    if (barPos == std::string::npos) return false;

    std::string timePart = line.substr(0, barPos);
    std::string contentPart = line.substr(barPos + 1);

    std::size_t colonPos = timePart.find(':');
    if (colonPos == std::string::npos) return false;
    if (timePart.find(':', colonPos + 1) != std::string::npos) return false;

    int h = 0, min = 0;
    if (!parseNonNegativeInt(timePart.substr(0, colonPos), h)) return false;
    if (!parseNonNegativeInt(timePart.substr(colonPos + 1), min)) return false;

    outTime = {h, min};
    if (!isValidTime(outTime)) return false;
    if (isBlankString(contentPart)) return false;

    outContent = contentPart;
    return true;
}

} // namespace

FileStatus saveToFile(DayNode* head, const std::string& filePath) {
    fs::path targetPath(filePath);
    fs::path parentPath = targetPath.parent_path();

    // 1. Tự tạo thư mục cha (ví dụ "data/") nếu chưa tồn tại
    if (!parentPath.empty()) {
        std::error_code ec;
        fs::create_directories(parentPath, ec);
        if (ec) {
            return FileStatus::OpenError;
        }
    }

    // 2. Mở file tạm để ghi trước (tránh hỏng file chính nếu mất điện/crash giữa chừng)
    fs::path tempPath(filePath + ".tmp");
    std::ofstream ofs(tempPath);
    if (!ofs.is_open()) {
        return FileStatus::OpenError;
    }

    // 3. Duyệt danh sách liên kết 2 tầng và ghi theo định dạng DD/MM/YYYY -> count -> HH:MM|content
    for (DayNode* day = head; day != nullptr; day = day->nextDay) {
        int eventCount = countEventsOnDay(day);
        if (eventCount == 0) {
            continue;
        }

        ofs << std::setfill('0') << std::setw(2) << day->date.day << "/"
            << std::setw(2) << day->date.month << "/"
            << std::setw(4) << day->date.year << "\n";
        ofs << eventCount << "\n";

        for (EventNode* ev = day->firstEvent; ev != nullptr; ev = ev->next) {
            ofs << std::setfill('0') << std::setw(2) << ev->startTime.hour << ":"
                << std::setw(2) << ev->startTime.minute << "|"
                << ev->content << "\n";
        }
    }

    // 4. Kiểm tra lỗi ghi (ví dụ hết dung lượng ổ đĩa)
    ofs.flush();
    if (!ofs.good()) {
        ofs.close();
        std::error_code rmEc;
        fs::remove(tempPath, rmEc);
        return FileStatus::WriteError;
    }
    ofs.close();

    // 5. Thay thế file đích bằng file tạm
    std::error_code renameEc;
    fs::rename(tempPath, targetPath, renameEc);
    if (renameEc) {
        std::error_code rmEc;
        fs::remove(tempPath, rmEc);
        return FileStatus::WriteError;
    }

    return FileStatus::Success;
}

FileStatus loadFromFile(DayNode*& head, const std::string& filePath) {
    std::error_code ec;
    bool exists = fs::exists(filePath, ec);
    if (ec) {
        return FileStatus::OpenError;
    }
    if (!exists) {
        return FileStatus::FileNotFound;
    }

    std::ifstream ifs(filePath);
    if (!ifs.is_open()) {
        return FileStatus::OpenError;
    }

    // Đọc vào danh sách tạm để nếu file hỏng giữa chừng không làm hỏng head hiện tại
    DayNode* tempHead = nullptr;
    std::string line;

    while (std::getline(ifs, line)) {
        stripTrailingCR(line);
        if (isBlankString(line)) {
            continue;
        }

        Date date{};
        if (!parseDateLine(line, date)) {
            clearList(tempHead);
            return FileStatus::FormatError;
        }

        std::string countLine;
        if (!std::getline(ifs, countLine)) {
            clearList(tempHead);
            return FileStatus::FormatError;
        }
        stripTrailingCR(countLine);

        int count = 0;
        if (!parseNonNegativeInt(countLine, count) || count < 1) {
            clearList(tempHead);
            return FileStatus::FormatError;
        }

        for (int i = 0; i < count; ++i) {
            std::string eventLine;
            if (!std::getline(ifs, eventLine)) {
                clearList(tempHead);
                return FileStatus::FormatError;
            }
            stripTrailingCR(eventLine);

            Time startTime{};
            std::string content;
            if (!parseEventLine(eventLine, startTime, content)) {
                clearList(tempHead);
                return FileStatus::FormatError;
            }

            insertEvent(tempHead, date, startTime, content);
        }
    }

    // Chỉ khi đọc thành công toàn bộ file mới thay thế head
    clearList(head);
    head = tempHead;
    return FileStatus::Success;
}
