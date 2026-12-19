#include <iostream>
#include <string>
#include "Date.h"
#include "LinkedList.h"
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
    // 1. Test compareDate, isValidTime, compareTime 
    check("TC01", "compareDate a < b", compareDate({1, 12, 2026}, {2, 12, 2026}) == -1);
    check("TC02", "compareDate a == b", compareDate({15, 6, 2026}, {15, 6, 2026}) == 0);
    check("TC03", "compareDate a > b", compareDate({1, 1, 2027}, {31, 12, 2026}) == 1);

    check("TC04", "isValidTime 00:00", isValidTime({0, 0}));
    check("TC05", "isValidTime 23:59", isValidTime({23, 59}));
    check("TC06", "isValidTime 24:00 invalid", !isValidTime({24, 0}));
    check("TC07", "isValidTime 12:60 invalid", !isValidTime({12, 60}));
    check("TC08", "isValidTime -1:10 invalid", !isValidTime({-1, 10}));

    check("TC09", "compareTime 08:30 < 09:00", compareTime({8, 30}, {9, 0}) == -1);
    check("TC10", "compareTime 10:15 == 10:15", compareTime({10, 15}, {10, 15}) == 0);
    check("TC11", "compareTime 14:00 > 13:59", compareTime({14, 0}, {13, 59}) == 1);

    // 2. Test findDay, findOrInsertDay, countDays 
    DayNode* head = nullptr;
    check("TC12", "Empty list countDays == 0", countDays(head) == 0);
    check("TC13", "Empty list findDay == nullptr", findDay(head, {1, 12, 2026}) == nullptr);
    check("TC14", "countEventsOnDay(nullptr) == 0", countEventsOnDay(nullptr) == 0);

    Date d1 = {1, 12, 2026};
    Date d3 = {3, 12, 2026};
    Date d5 = {5, 12, 2026};

    // Chèn không theo thứ tự: 05/12 -> 01/12 -> 03/12
    DayNode* node5 = findOrInsertDay(head, d5);
    DayNode* node1 = findOrInsertDay(head, d1);
    DayNode* node3 = findOrInsertDay(head, d3);

    check("TC15", "countDays == 3 after inserting 3 days", countDays(head) == 3);
    check("TC16", "Days sorted ascending (01 -> 03 -> 05)",
          head == node1 && head->nextDay == node3 && head->nextDay->nextDay == node5 && node5->nextDay == nullptr);

    DayNode* node3Again = findOrInsertDay(head, d3);
    check("TC17", "findOrInsertDay duplicate returns same node", node3Again == node3 && countDays(head) == 3);

    check("TC18", "findDay finds head, middle, tail",
          findDay(head, d1) == node1 && findDay(head, d3) == node3 && findDay(head, d5) == node5);
    check("TC19", "findDay returns nullptr for missing day",
          findDay(head, {2, 12, 2026}) == nullptr && findDay(head, {10, 12, 2026}) == nullptr);

    //3. Test insertEvent & time ordering 
    check("TC20", "insertEvent rejects invalid date", !insertEvent(head, {31, 4, 2026}, {8, 0}, "Sai ngay"));
    check("TC21", "insertEvent rejects invalid time", !insertEvent(head, d1, {25, 0}, "Sai gio"));

    check("TC22", "insertEvent into 01/12/2026 unsorted times",
          insertEvent(head, d1, {15, 0}, "Chieu") &&
          insertEvent(head, d1, {8, 0}, "Sang") &&
          insertEvent(head, d1, {20, 0}, "Toi") &&
          insertEvent(head, d1, {10, 0}, "Giua sang"));

    check("TC23", "countEventsOnDay(d1) == 4", countEventsOnDay(node1) == 4);

    EventNode* e1 = node1->firstEvent;
    EventNode* e2 = e1 ? e1->next : nullptr;
    EventNode* e3 = e2 ? e2->next : nullptr;
    EventNode* e4 = e3 ? e3->next : nullptr;
    check("TC24", "Events sorted ascending (08:00 -> 10:00 -> 15:00 -> 20:00)",
          e1 && e2 && e3 && e4 && e4->next == nullptr &&
          e1->content == "Sang" && e2->content == "Giua sang" &&
          e3->content == "Chieu" && e4->content == "Toi");

    // Sự kiện trùng giờ 08:00 -> giữ nguyên thứ tự thêm 
    check("TC25", "insertEvent duplicate time keeps insertion order",
          insertEvent(head, d1, {8, 0}, "Nop bai") &&
          countEventsOnDay(node1) == 5 &&
          node1->firstEvent->content == "Sang" &&
          node1->firstEvent->next->content == "Nop bai");

    // ===== 4. Test deleteEvent, deleteDay, clearList =====
    check("TC26", "deleteEvent invalid index returns false",
          !deleteEvent(head, d1, 0) && !deleteEvent(head, d1, 99) && !deleteEvent(head, {9, 12, 2026}, 1));

    // Danh sách d1 hiện tại: [1] Sang, [2] Nop bai, [3] Giua sang, [4] Chieu, [5] Toi
    check("TC27", "deleteEvent first event (index 1)",
          deleteEvent(head, d1, 1) && countEventsOnDay(node1) == 4 &&
          node1->firstEvent->content == "Nop bai");

    // Hiện tại: [1] Nop bai, [2] Giua sang, [3] Chieu, [4] Toi
    check("TC28", "deleteEvent middle event (index 2)",
          deleteEvent(head, d1, 2) && countEventsOnDay(node1) == 3 &&
          node1->firstEvent->next->content == "Chieu");

    // Hiện tại: [1] Nop bai, [2] Chieu, [3] Toi
    check("TC29", "deleteEvent last event (index 3)",
          deleteEvent(head, d1, 3) && countEventsOnDay(node1) == 2 &&
          node1->firstEvent->next->next == nullptr);

    // Xóa sự kiện duy nhất của d3 -> tự động xóa luôn DayNode d3
    insertEvent(head, d3, {9, 30}, "Hop nhom");
    check("TC30", "deleteEvent last remaining event auto-deletes DayNode",
          deleteEvent(head, d3, 1) && findDay(head, d3) == nullptr && countDays(head) == 2);

    // Xóa ngày không tồn tại -> không xóa nhầm ngày kế tiếp (d5)
    check("TC31", "deleteDay non-existent day returns false and keeps others",
          !deleteDay(head, {2, 12, 2026}) && findDay(head, d5) == node5 && countDays(head) == 2);

    // Xóa ngày đầu (d1) và ngày cuối (d5)
    check("TC32", "deleteDay head node (d1)",
          deleteDay(head, d1) && head == node5 && countDays(head) == 1);
    check("TC33", "deleteDay last node (d5)",
          deleteDay(head, d5) && head == nullptr && countDays(head) == 0);
    check("TC34", "deleteDay on empty list returns false", !deleteDay(head, d1));

    // Test clearList trên danh sách có nhiều ngày & sự kiện
    insertEvent(head, {10, 12, 2026}, {8, 0}, "A");
    insertEvent(head, {10, 12, 2026}, {9, 0}, "B");
    insertEvent(head, {12, 12, 2026}, {14, 0}, "C");
    clearList(head);
    check("TC35", "clearList sets head == nullptr and countDays == 0",
          head == nullptr && countDays(head) == 0);

    // Test clearList trên danh sách đã rỗng (không crash)
    clearList(head);
    check("TC36", "clearList on empty list is safe", head == nullptr);

    cout << "\n==========SUMMARY==========\n";
    cout << "Total Test Cases: " << passed + failed << "\n";
    cout << "Passed: " << passed << "\n";
    cout << "Failed: " << failed << "\n";

    return failed;
}
