#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include "Date.h"
#include "LinkedList.h"
#include "FileManager.h"
using namespace std;
namespace fs = std::filesystem;

int passed = 0;
int failed = 0;

void check(string ID, string testName, bool condition) {
    if (condition) {
        cout << ID << " " << testName << " PASSED\n";
        passed++;
    } else {
        cout << ID << " " << testName << " FAILED\n";
        failed++;
    }
}

void writeRawFile(const string& path, const string& content) {
    fs::path p(path);
    if (!p.parent_path().empty()) {
        fs::create_directories(p.parent_path());
    }
    ofstream ofs(path);
    ofs << content;
}

int main() {
    const string missingPath = "data/test_missing_events.txt";
    const string testPath    = "data/test_events.txt";
    const string corruptPath = "data/test_corrupt_events.txt";

    // Đảm bảo không còn file cũ trước khi test
    error_code ec;
    fs::remove(missingPath, ec);
    fs::remove(testPath, ec);
    fs::remove(corruptPath, ec);

    // ===== TC01: File chưa tồn tại (TC19 trong kế hoạch chiến lược) =====
    DayNode* head = nullptr;
    check("TC01", "loadFromFile on missing file returns FileNotFound",
          loadFromFile(head, missingPath) == FileStatus::FileNotFound && head == nullptr);

    // ===== TC02: Lưu & đọc lại danh sách rỗng =====
    check("TC02", "saveToFile empty list returns Success",
          saveToFile(head, testPath) == FileStatus::Success && fs::exists(testPath));
    check("TC03", "loadFromFile empty file returns Success and empty list",
          loadFromFile(head, testPath) == FileStatus::Success && head == nullptr);

    // ===== TC04-TC06: Lưu nhiều ngày/sự kiện rồi đọc lại vào danh sách mới (TC18) =====
    Date d1 = {1, 12, 2026};
    Date d3 = {3, 12, 2026};
    insertEvent(head, d3, {15, 0}, "Doc sach");
    insertEvent(head, d1, {14, 30}, "Hop nhom | Phong 302"); // Nội dung chứa dấu '|'
    insertEvent(head, d1, {8, 5}, "Di hoc");
    insertEvent(head, d1, {8, 5}, "Nop bai tap");            // Trùng giờ

    check("TC04", "saveToFile populated list returns Success",
          saveToFile(head, testPath) == FileStatus::Success && !fs::exists(testPath + ".tmp"));

    DayNode* loaded = nullptr;
    check("TC05", "loadFromFile restores exact days and event counts",
          loadFromFile(loaded, testPath) == FileStatus::Success &&
          countDays(loaded) == 2 &&
          countEventsOnDay(findDay(loaded, d1)) == 3 &&
          countEventsOnDay(findDay(loaded, d3)) == 1);

    DayNode* ld1 = findDay(loaded, d1);
    EventNode* e1 = ld1 ? ld1->firstEvent : nullptr;
    EventNode* e2 = e1 ? e1->next : nullptr;
    EventNode* e3 = e2 ? e2->next : nullptr;
    DayNode* ld3 = findDay(loaded, d3);
    EventNode* d3e1 = ld3 ? ld3->firstEvent : nullptr;

    check("TC06", "loadFromFile restores exact times, order, spaces and '|' char",
          e1 && e2 && e3 && d3e1 &&
          e1->startTime.hour == 8 && e1->startTime.minute == 5 && e1->content == "Di hoc" &&
          e2->startTime.hour == 8 && e2->startTime.minute == 5 && e2->content == "Nop bai tap" &&
          e3->startTime.hour == 14 && e3->startTime.minute == 30 && e3->content == "Hop nhom | Phong 302" &&
          d3e1->startTime.hour == 15 && d3e1->startTime.minute == 0 && d3e1->content == "Doc sach");

    // ===== TC07-TC11: Kiểm tra các trường hợp file sai định dạng (TC22) =====
    // Khi file lỗi, loaded hiện tại phải được giữ nguyên (không bị xóa mất)
    writeRawFile(corruptPath, "31/02/2026\n1\n08:00|Sai ngay\n");
    check("TC07", "loadFromFile rejects invalid date (31/02/2026) and preserves existing list",
          loadFromFile(loaded, corruptPath) == FileStatus::FormatError && countDays(loaded) == 2);

    writeRawFile(corruptPath, "01/12/2026\n1\n25:00|Sai gio\n");
    check("TC08", "loadFromFile rejects invalid time (25:00)",
          loadFromFile(loaded, corruptPath) == FileStatus::FormatError && countDays(loaded) == 2);

    writeRawFile(corruptPath, "01/12/2026\n1\n08:00 Thieu dau gach dung\n");
    check("TC09", "loadFromFile rejects line missing '|' separator",
          loadFromFile(loaded, corruptPath) == FileStatus::FormatError && countDays(loaded) == 2);

    writeRawFile(corruptPath, "01/12/2026\n3\n08:00|Chi co 1 dong\n");
    check("TC10", "loadFromFile rejects truncated file (count > actual lines)",
          loadFromFile(loaded, corruptPath) == FileStatus::FormatError && countDays(loaded) == 2);

    writeRawFile(corruptPath, "01/12/2026\nabc\n08:00|Count sai\n");
    check("TC11", "loadFromFile rejects non-numeric event count",
          loadFromFile(loaded, corruptPath) == FileStatus::FormatError && countDays(loaded) == 2);

    writeRawFile(corruptPath, "01/12/2026\n1\n08:00|   \n");
    check("TC12", "loadFromFile rejects blank event content",
          loadFromFile(loaded, corruptPath) == FileStatus::FormatError && countDays(loaded) == 2);

    // Dọn bộ nhớ và file test tạm
    clearList(head);
    clearList(loaded);
    fs::remove(testPath, ec);
    fs::remove(corruptPath, ec);

    cout << "\n==========SUMMARY==========\n";
    cout << "Total Test Cases: " << passed + failed << "\n";
    cout << "Passed: " << passed << "\n";
    cout << "Failed: " << failed << "\n";

    return failed;
}
