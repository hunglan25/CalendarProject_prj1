#include <iostream>
#include <string>
#include "Date.h"
#include "LinkedList.h"
#include "EventManager.h"
using namespace std;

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

int main() {
    Date today = {17, 12, 2026};
    DayNode* head = nullptr;

    // ===== 1. Kiểm tra mốc ngày biên (2028 là năm nhuận) =====
    Date past365   = {17, 12, 2025}; // -365 ngày
    Date past366   = {16, 12, 2025}; // -366 ngày
    Date past400   = {12, 11, 2025}; // -400 ngày
    Date future365 = {17, 12, 2027}; // +365 ngày
    Date future366 = {18, 12, 2027}; // +366 ngày
    Date future1095 = {16, 12, 2029}; // +1095 ngày (gồm 29/02/2028)
    Date future1096 = {17, 12, 2029}; // +1096 ngày

    check("TC01", "Boundary daysBetween checks",
          daysBetween(today, past365) == -365 &&
          daysBetween(today, past366) == -366 &&
          daysBetween(today, future365) == 365 &&
          daysBetween(today, future366) == 366 &&
          daysBetween(today, future1095) == 1095 &&
          daysBetween(today, future1096) == 1096);

    // ===== 2. Test addEvent validation =====
    check("TC02", "addEvent rejects invalid date (31/04/2026)",
          addEvent(head, {31, 4, 2026}, {8, 0}, "Sai ngay", today) == EventStatus::InvalidDate);
    check("TC03", "addEvent rejects invalid time (25:00)",
          addEvent(head, today, {25, 0}, "Sai gio", today) == EventStatus::InvalidTime);
    check("TC04", "addEvent rejects empty content",
          addEvent(head, today, {8, 0}, "", today) == EventStatus::EmptyContent);
    check("TC05", "addEvent rejects whitespace-only content",
          addEvent(head, today, {8, 0}, "   \t  ", today) == EventStatus::EmptyContent);

    // ===== 3. Test addEvent time limits (-365 / +1095) =====
    check("TC06", "addEvent allows exactly -365 days",
          addEvent(head, past365, {9, 0}, "Mot nam truoc", today) == EventStatus::Success);
    check("TC07", "addEvent rejects -366 days (TooFarInPast)",
          addEvent(head, past366, {9, 0}, "Qua han", today) == EventStatus::TooFarInPast);
    check("TC08", "addEvent allows exactly +1095 days",
          addEvent(head, future1095, {10, 30}, "Ba nam sau", today) == EventStatus::Success);
    check("TC09", "addEvent rejects +1096 days (TooFarInFuture)",
          addEvent(head, future1096, {10, 30}, "Qua 3 nam", today) == EventStatus::TooFarInFuture);

    // ===== 4. Test multiple & duplicate-time events on same day =====
    check("TC10", "addEvent multiple events on today",
          addEvent(head, today, {14, 30}, "Hop nhom", today) == EventStatus::Success &&
          addEvent(head, today, {8, 5}, "Di hoc", today) == EventStatus::Success &&
          addEvent(head, today, {8, 5}, "Nop bai", today) == EventStatus::Success &&
          countEventsOnDay(findDay(head, today)) == 3);

    // Thêm sự kiện ở +365 và +366 ngày để kiểm tra phạm vi tra cứu
    check("TC11", "addEvent at +365 and +366 days",
          addEvent(head, future365, {18, 0}, "Cuoi nam sau", today) == EventStatus::Success &&
          addEvent(head, future366, {19, 0}, "Ngoai pham vi xem", today) == EventStatus::Success);

    // ===== 5. Test isWithinViewRange & showEventsByDate =====
    check("TC12", "isWithinViewRange boundaries (-365..+365)",
          isWithinViewRange(past365, today) &&
          !isWithinViewRange(past366, today) &&
          isWithinViewRange(future365, today) &&
          !isWithinViewRange(future366, today));

    check("TC13", "showEventsByDate rejects invalid date",
          showEventsByDate(head, {30, 2, 2026}, today) == EventStatus::InvalidDate);
    check("TC14", "showEventsByDate allows +365 days",
          showEventsByDate(head, future365, today) == EventStatus::Success);
    check("TC15", "showEventsByDate rejects +366 days (OutOfViewRange)",
          showEventsByDate(head, future366, today) == EventStatus::OutOfViewRange);
    check("TC16", "showEventsByDate on day with no events returns Success",
          showEventsByDate(head, {20, 12, 2026}, today) == EventStatus::Success);

    cout << "\n--- Preview showTodayEvents ---\n";
    showTodayEvents(head, today);
    cout << "-------------------------------\n";

    // ===== 6. Test removeExpiredEvents =====
    // Chèn trực tiếp 2 ngày quá hạn bằng insertEvent (mô phỏng dữ liệu cũ từ file hoặc sang ngày mới)
    insertEvent(head, past400, {7, 0}, "Cu 400 ngay");
    insertEvent(head, past366, {8, 0}, "Cu 366 ngay");

    int beforeDays = countDays(head);
    int removed = removeExpiredEvents(head, today);
    check("TC17", "removeExpiredEvents deletes exactly 2 expired days (-400, -366)",
          removed == 2 && countDays(head) == beforeDays - 2);
    check("TC18", "Day at exactly -365 days is NOT deleted",
          findDay(head, past365) != nullptr &&
          findDay(head, past366) == nullptr &&
          findDay(head, past400) == nullptr);

    // Xóa toàn bộ nếu ngày hiện hành tiến xa về tương lai (ví dụ năm 2035)
    int remaining = countDays(head);
    int removedAll = removeExpiredEvents(head, {1, 1, 2035});
    check("TC19", "removeExpiredEvents deletes all when all expired",
          removedAll == remaining && head == nullptr && countDays(head) == 0);

    // Gọi trên danh sách rỗng -> an toàn, trả về 0
    check("TC20", "removeExpiredEvents on empty list returns 0",
          removeExpiredEvents(head, today) == 0 && head == nullptr);

    clearList(head);

    cout << "\n==========SUMMARY==========\n";
    cout << "Total Test Cases: " << passed + failed << "\n";
    cout << "Passed: " << passed << "\n";
    cout << "Failed: " << failed << "\n";

    return failed;
}
