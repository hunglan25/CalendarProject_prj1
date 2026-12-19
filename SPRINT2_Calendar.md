# SPRINT 2 – QUẢN LÝ SỰ KIỆN VÀ DANH SÁCH LIÊN KẾT HAI TẦNG

> **Dự án:** Calendar Project – Project 16 (C++17 Console Application)  
> **Chủ dự án:** Cá nhân  
> **Thời gian dự kiến:** 17/12/2026 – 20/12/2026 (4 ngày làm việc – tương ứng Ngày 4–7 trong kế hoạch chiến lược; có thể điều chỉnh theo tiến độ thực tế)  
> **Trạng thái đầu vào:** Sprint 1 đã hoàn thành (commit `d4099ed`), ứng dụng hiển thị lịch và điều hướng tháng/năm chạy ổn định với 0 cảnh báo G++.

---

## 1. Mục tiêu Sprint 2

Xây dựng trọn vẹn tầng **cấu trúc dữ liệu danh sách liên kết hai tầng** (`DayNode` → `EventNode`) và tầng **nghiệp vụ quản lý sự kiện** trong bộ nhớ RAM, đáp ứng toàn bộ yêu cầu về ghi nhớ và giới hạn thời gian của Project 16:

1. Lưu trữ sự kiện theo đúng mô hình đề bài: mỗi ngày là một `DayNode` (nút đầu chứa ngày), nối sang danh sách `EventNode` (chứa giờ bắt đầu và nội dung ghi nhớ).
2. Tự động sắp xếp `DayNode` tăng dần theo ngày và `EventNode` tăng dần theo giờ bắt đầu (`00:00` – `23:59`).
3. Thêm sự kiện mới có kiểm tra hợp lệ (ngày, giờ, nội dung, giới hạn tương lai không quá 3 năm / 1095 ngày).
4. Hiển thị mặc định sự kiện của ngày hiện hành (`Today`) và cho phép tra cứu sự kiện trong phạm vi ±1 năm (±365 ngày).
5. Tự động xóa sự kiện quá hạn hơn 1 năm (cũ hơn ngày hiện hành quá 365 ngày).
6. Quản lý bộ nhớ động an toàn bằng `new` / `delete`, giải phóng sạch bộ nhớ khi xóa nút hoặc thoát chương trình.

### 1.1. Phạm vi bắt buộc (đối chiếu Kế hoạch chiến lược)

| Mã | Yêu cầu / Quy tắc | Triển khai trong Sprint 2 |
|---|---|---|
| F04 | Thêm sự kiện (ngày, giờ bắt đầu, nội dung) | `addEvent()` |
| F05 | Quản lý sự kiện bằng danh sách liên kết | `LinkedList` module (`DayNode`, `EventNode`) |
| F08 | Mặc định hiển thị sự kiện ngày hiện hành | `showTodayEvents()` tích hợp vào `main.cpp` |
| F09 | Tra cứu sự kiện trong phạm vi ±365 ngày | `showEventsByDate()` |
| F10 | Tự động xóa sự kiện quá hạn > 365 ngày | `removeExpiredEvents()` |
| F11 | Giới hạn không tạo sự kiện sau > 1095 ngày | Kiểm tra trong `addEvent()` |
| BR04–BR10 | Nhiều sự kiện/ngày, giờ `00:00–23:59`, quy tắc `-365 / +365 / +1095` | Tích hợp vào `LinkedList` & `EventManager` |

### 1.2. Phần nền tảng & tiện ích đưa vào Sprint 2

- Bổ sung cấu trúc `Time` và các hàm so sánh/kiểm tra thời gian (`isValidTime`, `compareTime`, `compareDate`).
- Tách rõ 2 module độc lập: `LinkedList` (chỉ thao tác cấu trúc dữ liệu, không chứa `cin`/`cout` nghiệp vụ) và `EventManager` (xử lý quy tắc thời gian và hiển thị sự kiện).
- Viết bộ kiểm thử tự động riêng: `test/test_linked_list.cpp` và `test/test_event.cpp`.
- Tích hợp menu quản lý sự kiện cơ bản vào `main.cpp` để chạy thử luồng hoàn chỉnh trong RAM.

### 1.3. Ngoài phạm vi Sprint 2 (chuyển sang Sprint 3 & 4)

- Đọc/ghi file `data/events.txt` (`FileManager`) → **Sprint 3**.
- Điều hướng bằng phím trực tiếp (`<conio.h>`), đánh dấu `[ngày]` và `*` trên lịch → **Sprint 3–4**.
- Chức năng mở rộng: sửa sự kiện (`F12`), xóa sự kiện thủ công từ menu (`F13`) → **Sprint 4** (tuy nhiên hàm `deleteEvent()` ở tầng `LinkedList` sẽ được viết sẵn ở Sprint 2 để phục vụ kiểm thử và tái sử dụng).

---

## 2. Công nghệ, quy ước và kế thừa từ Sprint 1

### 2.1. Thành phần kế thừa từ Sprint 1

Sprint 2 tái sử dụng trực tiếp các hàm đã kiểm thử ở Sprint 1, **không viết lại**:

- Từ `include/Date.h`:
  - `struct Date { int day; int month; int year; };`
  - `isValidDate(const Date& date)`
  - `dateToDays(const Date& date)` (lưu ý: `dateToDays({1,1,1}) == 1`)
  - `daysBetween(const Date& from, const Date& to)` → trả về `dateToDays(to) - dateToDays(from)`:
    - Dương (`> 0`) nếu `to` ở **tương lai** so với `from`.
    - Âm (`< 0`) nếu `to` ở **quá khứ** so với `from`.
  - `getCurrentDate()`
- Từ `include/Calendar.h`:
  - `displayCalendar()`, `isValidMonthYear()`, `previousMonth()`, `nextMonth()`, `previousYear()`, `nextYear()`.

### 2.2. Quy ước bổ sung cho Sprint 2 (Con trỏ & Bộ nhớ động)

- Dùng `nullptr` thay cho `NULL` theo chuẩn C++17.
- Luôn kiểm tra `if (ptr == nullptr)` trước khi truy cập `ptr->...`.
- Không đặt `using namespace std;` trong bất kỳ file `.h` nào.
- Dùng `std::string` (include `<string>`), tránh `#include <bits/stdc++.h>`.
- Mọi nút cấp phát bằng `new` phải có đường giải phóng bằng `delete`; luôn gọi `clearList(head)` trước khi `return 0;` ở `main.cpp` và ở cuối các file test.
- Khi cần đọc chuỗi nội dung sự kiện có dấu cách (`std::getline`), luôn xử lý sạch ký tự `\n` còn sót trong buffer sau `std::cin >> ...`.

### 2.3. Quy ước trục thời gian (theo Kế hoạch chiến lược)

Đặt `diff = daysBetween(today, eventDate)`:

```text
 Quá khứ                         Hôm nay                         Tương lai

        diff < -365      -365 <= diff <= 365       365 < diff <= 1095       diff > 1095
 ──────────────────────┼───────────────────────┼─────────────────────────┼────────────────
   Quá hạn → Tự xóa    │   Được phép tra cứu   │  Được tạo & lưu trữ     │  Cấm tạo mới
   & không cho tạo mới │   và tạo sự kiện      │  (chưa cho tra cứu)     │
```

> **Lưu ý:** Nếu người dùng cố thêm sự kiện vào ngày quá khứ đã quá hạn (`diff < -365`), cần từ chối ngay để tránh vừa thêm xong đã bị xóa.

---

## 3. Trạng thái dự án đầu Sprint 2

| Hạng mục | Trạng thái | Ghi chú |
|---|---|---|
| `include/Date.h`, `src/Date.cpp` | ✅ Hoàn thành | Đủ 7 hàm Date, đã chặn `year < 1` trong `daysInMonth` |
| `include/Calendar.h`, `src/Calendar.cpp` | ✅ Hoàn thành | Hiển thị lịch 7 cột đúng mẫu + 5 hàm điều hướng |
| `main.cpp` | ✅ Hoàn thành Sprint 1 | Menu `[1]..[6]`, `[0]`, xử lý lỗi `cin` an toàn |
| `test/test_date.cpp`, `test/test_calendar.cpp` | ✅ Hoàn thành | Unit test cho Date & Calendar |
| `.gitignore` | 🟡 Đang staged | Cần chắc chắn dùng `*.exe`, `*.o`, `*.out` và commit |
| `LinkedList` module | ⬜ Chưa bắt đầu | Trọng tâm Sprint 2 |
| `EventManager` module | ⬜ Chưa bắt đầu | Trọng tâm Sprint 2 |

---

## 4. Cấu trúc thư mục mục tiêu sau Sprint 2

Giữ nguyên thư mục `test/` hiện tại của dự án:

```text
CalendarProject_Prj1/
├── include/
│   ├── Date.h            (cập nhật: thêm compareDate)
│   ├── Calendar.h
│   ├── LinkedList.h      (MỚI)
│   └── EventManager.h    (MỚI)
│
├── src/
│   ├── Date.cpp          (cập nhật: thêm compareDate)
│   ├── Calendar.cpp
│   ├── LinkedList.cpp    (MỚI)
│   └── EventManager.cpp  (MỚI)
│
├── test/
│   ├── test_date.cpp
│   ├── test_calendar.cpp
│   ├── test_linked_list.cpp  (MỚI)
│   └── test_event.cpp        (MỚI)
│
├── main.cpp              (cập nhật: tích hợp xem/thêm/tra cứu sự kiện)
├── .gitignore
└── SPRINT2_Calendar.md
```

---

# 5. Danh sách Task chi tiết

## Task 2.1 – Chốt gọn Sprint 1 & bổ sung tiện ích `Date` / `Time`

**Ưu tiên:** Cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 30–45 phút

### Mục tiêu

Dọn sạch trạng thái Git đầu Sprint 2 và bổ sung kiểu dữ liệu `Time` cùng các hàm so sánh ngày/giờ để làm nền tảng cho danh sách liên kết có thứ tự.

### Việc cần làm

1. Kiểm tra `.gitignore` chứa `*.exe`, `*.o`, `*.out` (không dùng `#`), bỏ track `calendar.exe` nếu còn (`git rm --cached calendar.exe`) và commit gọn gàng.
2. Trong `include/Date.h` & `src/Date.cpp`, bổ sung:
   ```cpp
   int compareDate(const Date& a, const Date& b);
   ```
   - Trả về `-1` nếu `a < b`, `0` nếu `a == b`, `1` nếu `a > b` (tái sử dụng `dateToDays()`).
3. Tạo `include/LinkedList.h` (hoặc đặt `struct Time` ngay đầu `LinkedList.h`) với:
   ```cpp
   struct Time {
       int hour;
       int minute;
   };

   bool isValidTime(const Time& t);
   int compareTime(const Time& a, const Time& b);
   ```
   - `isValidTime`: `0 <= hour <= 23` và `0 <= minute <= 59`.
   - `compareTime`: so sánh `hour * 60 + minute`, trả về `-1`, `0`, hoặc `1`.

### Test case tối thiểu

| Hàm | Đầu vào | Kết quả mong đợi |
|---|---|---|
| `compareDate` | `01/12/2026` vs `02/12/2026` | `-1` |
| `compareDate` | `15/06/2026` vs `15/06/2026` | `0` |
| `compareDate` | `01/01/2027` vs `31/12/2026` | `1` |
| `isValidTime` | `00:00`, `23:59`, `14:30` | `true` |
| `isValidTime` | `24:00`, `25:00`, `-1:10`, `12:60` | `false` |
| `compareTime` | `08:30` vs `09:00` | `-1` |
| `compareTime` | `10:15` vs `10:15` | `0` |

### Điều kiện hoàn thành

- [ ] `git status` sạch, không còn theo dõi file `.exe`.
- [ ] `compareDate()`, `isValidTime()`, `compareTime()` vượt qua toàn bộ test case.

---

## Task 2.2 – Thiết kế `EventNode`, `DayNode` & quản lý danh sách ngày

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 60–90 phút

### Mục tiêu

Xây dựng tầng 1 của danh sách liên kết hai tầng: tạo nút, tìm kiếm ngày và chèn `DayNode` giữ đúng thứ tự tăng dần theo ngày.

### Cấu trúc dữ liệu (`include/LinkedList.h`)

```cpp
#pragma once
#include <string>
#include "Date.h"

struct Time {
    int hour;
    int minute;
};

struct EventNode {
    Time startTime;
    std::string content;
    EventNode* next;
};

struct DayNode {
    Date date;
    EventNode* firstEvent;
    DayNode* nextDay;
};
```

### Các hàm cần xây dựng

```cpp
EventNode* createEventNode(const Time& startTime, const std::string& content);
DayNode* createDayNode(const Date& date);
DayNode* findDay(DayNode* head, const Date& date);
DayNode* findOrInsertDay(DayNode*& head, const Date& date);
```

### Hướng thực hiện

- **`createEventNode()`**: cấp phát `new EventNode{startTime, content, nullptr}`.
- **`createDayNode()`**: cấp phát `new DayNode{date, nullptr, nullptr}`.
- **`findDay(head, date)`**:
  - Duyệt từ `head`. Vì danh sách đã sắp xếp tăng dần theo ngày:
    - Nếu `compareDate(curr->date, date) == 0` → trả về `curr`.
    - Nếu `compareDate(curr->date, date) > 0` → dừng sớm, trả về `nullptr`.
- **`findOrInsertDay(head, date)`**:
  - Nếu `head == nullptr` hoặc `compareDate(date, head->date) < 0` → tạo `DayNode` mới chèn vào đầu danh sách, cập nhật `head` và trả về nút mới.
  - Nếu `compareDate(date, head->date) == 0` → trả về `head` (không tạo trùng).
  - Ngược lại, duyệt `curr` dừng khi `curr->nextDay == nullptr` hoặc `compareDate(curr->nextDay->date, date) >= 0`:
    - Nếu `curr->nextDay != nullptr && compareDate(curr->nextDay->date, date) == 0` → trả về `curr->nextDay`.
    - Ngược lại, tạo `DayNode` mới và chèn sau `curr`, trả về nút mới.

### Điều kiện hoàn thành

- [ ] Tạo được `include/LinkedList.h` và `src/LinkedList.cpp`.
- [ ] Chèn các ngày theo thứ tự ngẫu nhiên (VD: `05/12`, `01/12`, `03/12`) → danh sách tự động sắp xếp thành `01/12 → 03/12 → 05/12`.
- [ ] Gọi `findOrInsertDay` 2 lần cho cùng một ngày trả về cùng một địa chỉ con trỏ (không tạo `DayNode` trùng).

---

## Task 2.3 – Chèn `EventNode` theo thứ tự giờ tăng dần

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 60–90 phút

### Mục tiêu

Xây dựng tầng 2 của danh sách liên kết: chèn sự kiện vào đúng `DayNode` sao cho danh sách sự kiện trong ngày luôn tăng dần theo `startTime`.

### Hàm cần xây dựng

```cpp
bool insertEvent(DayNode*& head, const Date& date, const Time& startTime, const std::string& content);
```

### Hướng thuật toán

1. Kiểm tra `isValidDate(date)` và `isValidTime(startTime)` (nếu sai trả về `false`).
2. Gọi `DayNode* day = findOrInsertDay(head, date);`.
3. Tạo `EventNode* newNode = createEventNode(startTime, content);`.
4. Chèn `newNode` vào danh sách `day->firstEvent`:
   - Trường hợp 1: `day->firstEvent == nullptr` hoặc `compareTime(startTime, day->firstEvent->startTime) < 0` → chèn vào đầu (`newNode->next = day->firstEvent; day->firstEvent = newNode;`).
   - Trường hợp 2: Duyệt `curr = day->firstEvent` cho đến khi `curr->next == nullptr` hoặc `compareTime(startTime, curr->next->startTime) < 0` → chèn sau `curr`.
   - *(Lưu ý: dùng điều kiện `< 0` thay vì `<= 0` để khi có **2 sự kiện trùng giờ**, sự kiện thêm sau đứng sau sự kiện thêm trước — giữ đúng thứ tự nhập và cho phép lưu cả hai sự kiện theo TC11.)*

### Test case tối thiểu

- Chèn vào ngày `01/12/2026` theo thứ tự: `15:00`, `08:00`, `20:00`, `10:00` → kết quả duyệt là `08:00 → 10:00 → 15:00 → 20:00`.
- Chèn 2 sự kiện trùng giờ `08:00` (`"Di hoc"`, `"Nop bai"`) → cả hai đều được lưu và giữ đúng thứ tự `"Di hoc"` trước `"Nop bai"`.

### Điều kiện hoàn thành

- [ ] Sự kiện trong một ngày luôn tự động đúng thứ tự giờ tăng dần.
- [ ] Cho phép nhiều sự kiện trong cùng một ngày, kể cả trùng giờ.
- [ ] Không làm hỏng liên kết `nextDay` của các `DayNode` khác.

---

## Task 2.4 – Xóa sự kiện, xóa ngày & giải phóng bộ nhớ

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 60–90 phút

### Mục tiêu

Hoàn thiện các thao tác xóa và dọn dẹp bộ nhớ động cho danh sách liên kết hai tầng, bảo đảm **không rò rỉ bộ nhớ (memory leak)** và **không lỗi con trỏ treo (dangling pointer)**.

### Các hàm cần xây dựng

```cpp
void clearEventsOfDay(DayNode* day);
bool deleteEvent(DayNode*& head, const Date& date, int eventIndex); // 1-based index
bool deleteDay(DayNode*& head, const Date& date);
void clearList(DayNode*& head);
int countDays(DayNode* head);
int countEventsOnDay(DayNode* day);
```

### Hướng thực hiện

1. **`clearEventsOfDay(DayNode* day)`**:
   - Nếu `day == nullptr` → `return`.
   - Dùng vòng `while (day->firstEvent != nullptr)`: lưu `temp = day->firstEvent`, tiến `day->firstEvent = temp->next`, rồi `delete temp;`.
2. **`deleteDay(DayNode*& head, const Date& date)`**:
   - Tìm `DayNode` có `date` cùng con trỏ `prev`.
   - Không tìm thấy → trả về `false`.
   - Gỡ nút khỏi chuỗi `DayNode` (cập nhật `head` nếu là nút đầu, ngược lại cập nhật `prev->nextDay`).
   - Gọi `clearEventsOfDay(target)` **trước**, sau đó `delete target;`.
   - Trả về `true`.
3. **`deleteEvent(DayNode*& head, const Date& date, int eventIndex)`** (`eventIndex` bắt đầu từ `1`):
   - Tìm `day = findDay(head, date)`. Nếu không có hoặc `eventIndex < 1` → trả về `false`.
   - Duyệt đến nút sự kiện thứ `eventIndex`, gỡ khỏi chuỗi và `delete`.
   - **Quy tắc sạch dữ liệu:** Nếu sau khi xóa sự kiện đó mà `day->firstEvent == nullptr` (ngày không còn sự kiện nào), gọi luôn `deleteDay(head, date)` để không giữ `DayNode` rỗng trong bộ nhớ.
4. **`clearList(DayNode*& head)`**:
   - Duyệt toàn bộ `DayNode`: với mỗi nút, gọi `clearEventsOfDay(curr)` rồi `delete curr`.
   - Cuối cùng đặt `head = nullptr;`.

### Test case tối thiểu

- Xóa toàn bộ danh sách rỗng (`head == nullptr`) → không crash.
- Xóa sự kiện đầu, giữa, cuối trong một ngày có 3 sự kiện.
- Xóa sự kiện duy nhất của một ngày → `DayNode` đó tự động bị xóa khỏi danh sách (`findDay` trả về `nullptr`).
- Xóa `DayNode` ở đầu, giữa, cuối danh sách nhiều ngày → các `DayNode` còn lại vẫn liên kết đúng.
- Gọi `clearList(head)` → `head == nullptr` và `countDays(head) == 0`.

### Điều kiện hoàn thành

- [ ] Toàn bộ hàm xóa chạy đúng ở cả 3 vị trí: đầu, giữa, cuối.
- [ ] Xóa `DayNode` luôn giải phóng toàn bộ `EventNode` con trước khi `delete DayNode`.
- [ ] `clearList()` đặt `head = nullptr` sau khi giải phóng.

---

## Task 2.5 – Xây dựng `EventManager` & kiểm tra giới hạn thời gian

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 60–90 phút

### Mục tiêu

Tạo `include/EventManager.h` và `src/EventManager.cpp` để áp dụng các quy tắc nghiệp vụ (BR04–BR10) trước khi thao tác trên `LinkedList`.

### Hằng số quy tắc nghiệp vụ

```cpp
constexpr long long MAX_PAST_DAYS = 365;     // 1 năm quá khứ
constexpr long long MAX_VIEW_FUTURE_DAYS = 365; // 1 năm tra cứu tương lai
constexpr long long MAX_FUTURE_DAYS = 1095;  // 3 năm tạo sự kiện tương lai
```

### Hàm cần xây dựng

```cpp
enum class EventStatus {
    Success,
    InvalidDate,
    InvalidTime,
    EmptyContent,
    TooFarInPast,
    TooFarInFuture,
    OutOfViewRange
};

EventStatus addEvent(DayNode*& head, const Date& eventDate,
                     const Time& startTime, const std::string& content,
                     const Date& today);
```

*(Truyền `today` làm tham số — thay vì gọi cứng `getCurrentDate()` bên trong — giúp bạn dễ dàng viết unit test với ngày cố định ở Task 2.8! Ở `main.cpp` chỉ cần truyền `getCurrentDate()`.)*

### Quy trình kiểm tra trong `addEvent()`

1. Kiểm tra `isValidDate(eventDate)` → sai trả về `EventStatus::InvalidDate`.
2. Kiểm tra `isValidTime(startTime)` → sai trả về `EventStatus::InvalidTime`.
3. Kiểm tra nội dung không rỗng (và không chỉ toàn khoảng trắng) → sai trả về `EventStatus::EmptyContent`.
4. Tính `long long diff = daysBetween(today, eventDate);`:
   - Nếu `diff < -MAX_PAST_DAYS` (cũ hơn 365 ngày) → trả về `EventStatus::TooFarInPast`.
   - Nếu `diff > MAX_FUTURE_DAYS` (sau quá 1095 ngày) → trả về `EventStatus::TooFarInFuture`.
5. Gọi `insertEvent(head, eventDate, startTime, content)` → trả về `EventStatus::Success`.

### Test case tối thiểu (giả sử `today = 17/12/2026`)

| Trường hợp | `diff = daysBetween(today, eventDate)` | Kết quả mong đợi |
|---|---:|---|
| Ngày `31/04/2026` | — | `InvalidDate` |
| Giờ `25:00` | — | `InvalidTime` |
| Nội dung `""` hoặc `"   "` | — | `EmptyContent` |
| Sự kiện sau đúng `1095` ngày | `+1095` | `Success` (TC12) |
| Sự kiện sau `1096` ngày | `+1096` | `TooFarInFuture` (TC13) |
| Sự kiện trước đúng `365` ngày | `-365` | `Success` |
| Sự kiện trước `366` ngày | `-366` | `TooFarInPast` |

### Điều kiện hoàn thành

- [ ] Tách được `EventManager.h` và `EventManager.cpp`.
- [ ] `addEvent()` chặn đúng mọi dữ liệu sai và các mốc biên `-365`, `-366`, `+1095`, `+1096`.

---

## Task 2.6 – Hiển thị sự kiện ngày hiện hành & tra cứu trong phạm vi ±1 năm

**Ưu tiên:** Cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 45–60 phút

### Mục tiêu

Hiển thị danh sách sự kiện rõ ràng theo định dạng `HH:MM - Nội dung`, hỗ trợ hiển thị mặc định sự kiện hôm nay (`F08`) và tra cứu sự kiện theo ngày trong phạm vi ±365 ngày (`F09`).

### Các hàm cần xây dựng (`EventManager.h` / `EventManager.cpp`)

```cpp
bool isWithinViewRange(const Date& eventDate, const Date& today);
EventStatus showEventsByDate(DayNode* head, const Date& date, const Date& today);
void showTodayEvents(DayNode* head, const Date& today);
```

### Quy tắc hiển thị

- `isWithinViewRange(date, today)`: trả về `true` khi `-365 <= daysBetween(today, date) <= 365`.
- `showEventsByDate(head, date, today)`:
  1. Nếu `!isValidDate(date)` → báo lỗi, trả về `EventStatus::InvalidDate`.
  2. Nếu `!isWithinViewRange(date, today)` → in thông báo chỉ được tra cứu trong phạm vi ±1 năm so với ngày hiện hành, trả về `EventStatus::OutOfViewRange`.
  3. Gọi `DayNode* day = findDay(head, date);`:
     - Nếu `day == nullptr || day->firstEvent == nullptr` → in `No events for DD/MM/YYYY.`
     - Ngược lại → in danh sách đánh số `1.`, `2.`, ... với giờ định dạng 2 chữ số (`08:05` dùng `std::setw(2) << std::setfill('0')` và nhớ khôi phục `std::setfill(' ')` sau đó!).
- Ví dụ đầu ra:
  ```text
  Events on 17/12/2026:
   1. 08:00 - Di hoc
   2. 14:30 - Hop nhom
   3. 20:00 - On bai
  ```

### Test case tối thiểu

- Tra cứu ngày có nhiều sự kiện → hiển thị đúng thứ tự giờ tăng dần, có số `0` đứng trước giờ/phút < 10 (`08:05`).
- Tra cứu ngày không có sự kiện → hiển thị thông báo phù hợp (TC21).
- Tra cứu ngày sau đúng `365` ngày → cho phép (TC16).
- Tra cứu ngày sau `366` ngày (dù đã có sự kiện được lưu ở mức +400 ngày) → từ chối theo quy tắc phạm vi tra cứu (TC17).

### Điều kiện hoàn thành

- [ ] Định dạng giờ luôn đủ 2 chữ số (`08:00`, không in `8:0`).
- [ ] Không làm ảnh hưởng `std::setfill(' ')` của bảng lịch ở `Calendar.cpp`.
- [ ] Vượt qua TC16, TC17, TC21.

---

## Task 2.7 – Tự động xóa sự kiện quá hạn (> 365 ngày)

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 45–60 phút

### Mục tiêu

Tự động dọn dẹp toàn bộ `DayNode` (và các `EventNode` bên trong) cũ hơn ngày hiện hành quá 365 ngày (`F10`, `BR08`).

### Hàm cần xây dựng (`EventManager.h` / `EventManager.cpp`)

```cpp
int removeExpiredEvents(DayNode*& head, const Date& today);
```

*(Trả về số lượng `DayNode` đã bị xóa để dễ kiểm thử và ghi nhận.)*

### Hướng thuật toán

Vì danh sách `DayNode` đã được sắp xếp **tăng dần theo ngày**, tất cả các ngày quá hạn đều nằm ở **đầu danh sách**:

```cpp
int removedDays = 0;
while (head != nullptr && daysBetween(today, head->date) < -MAX_PAST_DAYS) {
    DayNode* expired = head;
    head = head->nextDay;
    clearEventsOfDay(expired);
    delete expired;
    removedDays++;
}
return removedDays;
```

### Test case tối thiểu

- Ngày cũ đúng `365` ngày (`diff == -365`) → **không** bị xóa (TC14).
- Ngày cũ `366` ngày (`diff == -366`) → **tự động xóa** (TC15).
- Danh sách có 2 ngày quá hạn (`-400`, `-366`) và 2 ngày còn hạn (`-365`, `+10`) → xóa đúng 2 nút đầu, `head` trỏ tới nút `-365`, trả về `2`.
- Danh sách toàn bộ đều quá hạn → sau khi chạy `head == nullptr`.
- Danh sách rỗng → trả về `0`, không crash.

### Điều kiện hoàn thành

- [ ] Vượt qua TC14, TC15 và các case biên danh sách rỗng / xóa toàn bộ.
- [ ] Giải phóng sạch cả `EventNode` con lẫn `DayNode` cha.

---

## Task 2.8 – Kiểm thử tổng thể, tích hợp `main.cpp` & hoàn thiện Sprint 2

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 90–120 phút

### Mục tiêu

Viết bộ test tự động cho `LinkedList` và `EventManager`, tích hợp luồng quản lý sự kiện (trong RAM) vào `main.cpp`, biên dịch không cảnh báo và đẩy lên GitHub.

### 1. Bộ kiểm thử tự động

- Tạo `test/test_linked_list.cpp`: kiểm thử Task 2.1–2.4 (chèn ngày ngẫu nhiên, chèn sự kiện theo giờ, trùng giờ, xóa đầu/giữa/cuối, xóa sự kiện duy nhất tự xóa ngày, `clearList`).
- Tạo `test/test_event.cpp`: kiểm thử Task 2.5–2.7 (TC09–TC17, TC20, TC21 trong Kế hoạch chiến lược).

### 2. Tích hợp vào `main.cpp`

Mở rộng menu hiện tại của Sprint 1:

- Khai báo `DayNode* eventList = nullptr;` đầu `main()`.
- Ở mỗi vòng lặp:
  - Gọi `removeExpiredEvents(eventList, today);` (đảm bảo dữ liệu quá hạn được dọn).
  - Hiển thị lịch tháng hiện hành (`displayCalendar(currentMonth, currentYear)`).
  - Hiển thị mặc định sự kiện hôm nay (`showTodayEvents(eventList, today)`).
  - Bổ sung lựa chọn menu:
    - `[7] Add Event` (nhập ngày `dd mm yyyy`, giờ `hh mm`, nội dung bằng `getline`, gọi `addEvent()` và in thông báo kết quả tương ứng với `EventStatus`).
    - `[8] View Events by Date` (nhập ngày `dd mm yyyy`, gọi `showEventsByDate()`).
- Trước khi `return 0;`, luôn gọi `clearList(eventList);`.

### 3. Lệnh biên dịch & chạy kiểm thử

Biên dịch toàn bộ ứng dụng:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude main.cpp src/Date.cpp src/Calendar.cpp src/LinkedList.cpp src/EventManager.cpp -o calendar.exe
.\calendar.exe
```

Biên dịch & chạy các bộ test riêng:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude test/test_linked_list.cpp src/Date.cpp src/LinkedList.cpp -o test_linked_list.exe
.\test_linked_list.exe

g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude test/test_event.cpp src/Date.cpp src/LinkedList.cpp src/EventManager.cpp -o test_event.exe
.\test_event.exe
```

### Điều kiện hoàn thành Sprint 2

- [ ] `test_linked_list.exe` và `test_event.exe` đạt 100% PASSED.
- [ ] `calendar.exe` biên dịch với `-Wall -Wextra -pedantic` có 0 lỗi, 0 cảnh báo.
- [ ] Có thể thêm nhiều sự kiện, xem sự kiện hôm nay, tra cứu sự kiện trong ±365 ngày.
- [ ] Chặn đúng sự kiện sai giờ, sai ngày, rỗng nội dung, quá 1095 ngày.
- [ ] Tự động xóa sự kiện cũ hơn 365 ngày và gọi `clearList()` khi thoát.
- [ ] Không có file `.exe` hay `.o` trong `git status`; đã commit và push lên GitHub.

---

# 6. Kế hoạch thời gian Sprint 2 (4 ngày)

| Buổi | Task | Kết quả cuối buổi |
|---|---|---|
| Ngày 4 – 17/12 | Task 2.1, Task 2.2 | Chốt `.gitignore`, có `Time`, `compareDate`, `EventNode`, `DayNode` và chèn ngày có thứ tự |
| Ngày 5 – 18/12 | Task 2.3, Task 2.4 | Hoàn thiện chèn sự kiện theo giờ, xóa nút và `clearList()`; pass `test_linked_list.exe` |
| Ngày 6 – 19/12 | Task 2.5, Task 2.6 | Hoàn thiện `EventManager`: `addEvent()`, kiểm tra giới hạn thời gian và hiển thị/tra cứu |
| Ngày 7 – 20/12 | Task 2.7, Task 2.8 | Hoàn thiện `removeExpiredEvents()`, pass `test_event.exe`, tích hợp `main.cpp` và push GitHub |

---

# 7. Quy trình Git đề xuất trong Sprint 2

Tiếp tục commit theo từng mốc ổn định trên nhánh `main`:

```text
chore: fix gitignore and untrack executable files
feat(date): add compareDate helper
feat(list): implement DayNode and EventNode linked list operations
test(list): add unit tests for two-level linked list
feat(event): implement EventManager with time range validation
feat(event): add event display and auto-remove expired events
test(event): add Sprint 2 EventManager test cases
feat(app): integrate event management into main menu
```

---

# 8. Rủi ro và lưu ý kỹ thuật đặc thù Sprint 2

| Rủi ro | Hậu quả | Cách phòng tránh |
|---|---|---|
| Truy cập con trỏ `nullptr` (`curr->next` khi `curr == nullptr`) | Crash chương trình (Segmentation Fault) | Luôn kiểm tra `curr != nullptr` trước khi dereference |
| Xóa `DayNode` mà quên xóa `EventNode` con | Rò rỉ bộ nhớ (Memory Leak) | Luôn gọi `clearEventsOfDay(day)` trước `delete day` |
| Quên gán `head = nullptr` trong `clearList()` | Con trỏ treo (Dangling Pointer) nếu dùng lại `head` | Truyền `DayNode*& head` theo tham chiếu và gán `head = nullptr` |
| Dùng `std::getline()` ngay sau `std::cin >> ...` | Bị trôi dòng, đọc chuỗi rỗng `""` | Gọi `cin.ignore(numeric_limits<streamsize>::max(), '\n')` trước `getline` |
| Nhầm thứ tự tham số `daysBetween(today, eventDate)` | Ngược dấu quá khứ/tương lai → xóa nhầm sự kiện tương lai | Luôn nhớ `daysBetween(from, to) = to - from`; viết test biên `-366`, `-365`, `+1095`, `+1096` |
| Dùng `std::setfill('0')` khi in giờ mà không reset | Các bảng lịch in sau bị đầy số `0` thay vì dấu cách (`0001`) | Đặt lại `std::cout << std::setfill(' ')` ngay sau khi in `HH:MM` |

---

# 9. Tiêu chí đánh giá Sprint 2

| Hạng mục | Trọng số |
|---|---:|
| Cấu trúc danh sách liên kết hai tầng chính xác & có thứ tự | 35% |
| Quản lý bộ nhớ động an toàn (xóa nút & `clearList`) | 20% |
| Nghiệp vụ thời gian (`-365`, `+365`, `+1095`) & tự động xóa quá hạn | 25% |
| Kiểm thử tự động (`test_linked_list`, `test_event`) | 10% |
| Tích hợp `main.cpp`, tổ chức mã nguồn & Git sạch | 10% |
| **Tổng** | **100%** |

---

# 10. Việc cần làm tiếp theo

Bắt đầu ngay từ **Task 2.1**:
1. Chốt `.gitignore` (`*.exe`, `*.o`, `*.out`) và commit lên nhánh `main`.
2. Thêm `compareDate()` vào `include/Date.h` và `src/Date.cpp`.
3. Tạo `include/LinkedList.h` và `src/LinkedList.cpp` để bắt đầu xây dựng `Time`, `EventNode` và `DayNode`.

---

## Nhật ký cập nhật Sprint 2

| Ngày | Nội dung cập nhật | Trạng thái |
|---|---|---|
| 17/12/2026 | Hoàn thành Sprint 1 (`d4099ed`); lập kế hoạch chi tiết Sprint 2 | Sẵn sàng bắt đầu Task 2.1 |

> Cập nhật bảng này sau mỗi buổi làm việc để theo dõi tiến độ thực tế.
