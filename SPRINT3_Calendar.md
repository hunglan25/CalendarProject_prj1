# SPRINT 3 – LƯU TRỮ DỮ LIỆU FILE, GIAO DIỆN PHÍM ĐIỀU HƯỚNG & TÍCH HỢP MVP

> **Dự án:** Calendar Project – Project 16 (C++17 Console Application)  
> **Chủ dự án:** Cá nhân  
> **Thời gian dự kiến:** 21/12/2026 – 23/12/2026 (3 ngày làm việc – tương ứng Ngày 8–10 trong kế hoạch chiến lược; có thể điều chỉnh theo tiến độ thực tế)  
> **Trạng thái đầu vào:** Sprint 1 & Sprint 2 đã hoàn thành; 4 module (`Date`, `Calendar`, `LinkedList`, `EventManager`) và 4 bộ test (`test_date`, `test_calendar`, `test_linked_list` 36/36, `test_event` 20/20) hoạt động ổn định với 0 cảnh báo G++.

---

## 1. Mục tiêu Sprint 3

Hoàn thiện **Sản phẩm khả dụng tối thiểu (MVP)** đáp ứng **100% các yêu cầu bắt buộc (F01–F11) và quy tắc nghiệp vụ (BR01–BR11)** của đề bài Project 16:

1. Lưu toàn bộ sự kiện từ danh sách liên kết hai tầng xuống file văn bản `data/events.txt` (không mất dữ liệu khi tắt chương trình – **BR11**).
2. Khôi phục tự động danh sách sự kiện từ `data/events.txt` khi mở chương trình (**F07**), sau đó tự động xóa sự kiện quá hạn > 365 ngày (**F10**).
3. Xử lý an toàn mọi tình huống file: file chưa tồn tại, file rỗng, file bị hỏng/sai định dạng (không crash, không ghi đè dữ liệu lỗi), và ghi file an toàn qua file tạm.
4. Tách tầng giao diện ra `UI` module (`include/UI.h`, `src/UI.cpp`) để hoàn thiện đủ **6 module** theo kiến trúc chiến lược.
5. Nâng cấp hiển thị lịch đánh dấu ngày đang chọn `[dd]` và ngày có sự kiện `*`, hỗ trợ điều hướng trực tiếp bằng bàn phím (`<conio.h>` trên Windows – **F02, F03**).
6. Tích hợp toàn bộ 6 module, viết unit test cho `FileManager` và kiểm thử luồng MVP hoàn chỉnh.

### 1.1. Phạm vi bắt buộc (đối chiếu Kế hoạch chiến lược)

| Mã | Yêu cầu / Quy tắc | Triển khai trong Sprint 3 |
|---|---|---|
| F02, F03 | Điều hướng tháng/năm bằng phím | Điều hướng phím trực tiếp bằng `_getch()` (`A/D`, `W/S`,...) |
| F06 | Ghi dữ liệu từ danh sách liên kết vào file | `saveToFile()` ghi ra `data/events.txt` qua file tạm |
| F07 | Đọc dữ liệu từ file khi mở chương trình | `loadFromFile()` khôi phục `DayNode`/`EventNode` |
| F08 | Mặc định hiển thị sự kiện ngày hiện hành | Mặc định `selectedDate = today`, hiển thị sự kiện ngay dưới lịch |
| BR11 | Dữ liệu không bị mất khi tắt chương trình | Tự động lưu ngay sau khi thêm sự kiện hoặc xóa sự kiện quá hạn |
| TC18, TC19, TC22 | Tắt mở lại còn dữ liệu; file không tồn tại; file sai định dạng | Kiểm chứng trong `test/test_file.cpp` |

### 1.2. Ngoài phạm vi Sprint 3 (chuyển sang Sprint 4 – Hoàn thiện sản phẩm)

- Sửa sự kiện (`F12` – `editEvent`) và xóa sự kiện thủ công từ giao diện (`F13` – `removeEvent`).
- Tô màu giao diện Console (ANSI escape codes / Windows Console API).
- Viết `README.md` hoàn chỉnh, báo cáo dự án và kịch bản demo bảo vệ.

---

## 2. Thiết kế lưu trữ file & kiến trúc 6 module

### 2.1. Định dạng file `data/events.txt`

Theo Mục VI của Kế hoạch chiến lược, mỗi khối dữ liệu đại diện cho một `DayNode` (đã sắp xếp tăng dần theo ngày) và danh sách `EventNode` của ngày đó (đã sắp xếp tăng dần theo giờ):

```text
01/12/2026
3
08:00|Di hoc
14:00|Hop nhom
20:00|On bai
03/12/2026
2
07:00|Thi
15:00|Doc sach
```

**Quy tắc định dạng chặt chẽ:**
- Dòng 1 của mỗi khối: ngày theo chuẩn `DD/MM/YYYY` (2 chữ số ngày, 2 chữ số tháng, 4 chữ số năm).
- Dòng 2 của mỗi khối: số nguyên dương `count` (số lượng sự kiện của ngày đó).
- `count` dòng tiếp theo: `HH:MM|nội dung sự kiện` (`HH` từ `00` đến `23`, `MM` từ `00` đến `59`, phân cách bằng ký tự `|`).
- Nếu danh sách rỗng (`head == nullptr`), file `data/events.txt` là file rỗng (0 dòng).
- **Lưu ý ký tự `|`:** Nếu nội dung có chứa dấu `|`, parser dùng `line.find('|')` (lấy vị trí `|` **đầu tiên** sau `HH:MM`) nên phần nội dung phía sau vẫn đọc nguyên vẹn không bị cắt mất.

### 2.2. Quy trình ghi file an toàn (Atomic-style Write)

Để tránh mất toàn bộ `events.txt` nếu chương trình bị tắt đột ngột giữa lúc ghi:
1. Tự tạo thư mục cha (`data/`) nếu chưa có bằng `std::filesystem::create_directories()`.
2. Ghi toàn bộ danh sách liên kết vào file tạm `data/events.txt.tmp`.
3. Kiểm tra luồng ghi không lỗi (`ofs.good()`) rồi đóng file.
4. Thay thế file đích `data/events.txt` bằng file tạm (`std::filesystem::rename()`).

### 2.3. Kiến trúc 6 module sau Sprint 3

```text
CalendarProject_Prj1/
├── include/
│   ├── Date.h
│   ├── Calendar.h        (cập nhật: thêm overload hiển thị đánh dấu [dd] và *)
│   ├── LinkedList.h
│   ├── EventManager.h
│   ├── FileManager.h     (MỚI)
│   └── UI.h              (MỚI)
│
├── src/
│   ├── Date.cpp
│   ├── Calendar.cpp      (cập nhật)
│   ├── LinkedList.cpp
│   ├── EventManager.cpp
│   ├── FileManager.cpp   (MỚI)
│   └── UI.cpp            (MỚI)
│
├── data/
│   └── events.txt        (tự sinh khi chạy, thêm data/*.tmp vào .gitignore)
│
├── test/
│   ├── test_date.cpp
│   ├── test_calendar.cpp
│   ├── test_linked_list.cpp
│   ├── test_event.cpp
│   └── test_file.cpp     (MỚI)
│
├── main.cpp              (gọn nhẹ: khởi tạo, gọi FileManager & vòng lặp UI)
├── .gitignore
├── SPRINT2_Calendar.md
└── SPRINT3_Calendar.md
```

---

## 3. Trạng thái dự án đầu Sprint 3

| Module / Hạng mục | Trạng thái | Ghi chú |
|---|---|---|
| `Date` (`Date.h/.cpp`) | ✅ Hoàn thành | Đủ 8 hàm kể cả `compareDate` |
| `Calendar` (`Calendar.h/.cpp`) | ✅ Hoàn thành Sprint 1 | Cần bổ sung đánh dấu `[dd]` và `*` |
| `LinkedList` (`LinkedList.h/.cpp`) | ✅ Hoàn thành | 36/36 test case PASSED |
| `EventManager` (`EventManager.h/.cpp`) | ✅ Hoàn thành | 20/20 test case PASSED |
| `FileManager` (`FileManager.h/.cpp`) | ⬜ Chưa bắt đầu | Trọng tâm Ngày 8 |
| `UI` (`UI.h/.cpp`) | ⬜ Chưa bắt đầu | Trọng tâm Ngày 9 |
| `test/test_file.cpp` | ⬜ Chưa bắt đầu | Trọng tâm Ngày 8 & 10 |

---

# 4. Danh sách Task chi tiết

## Task 3.1 – Thiết kế `FileManager.h` & triển khai ghi file (`saveToFile`)

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 60–90 phút

### Mục tiêu

Tạo `include/FileManager.h` và `src/FileManager.cpp`, triển khai hàm ghi toàn bộ danh sách liên kết hai tầng ra file văn bản an toàn qua file tạm.

### Khai báo đề xuất (`include/FileManager.h`)

```cpp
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
```

### Hướng thực hiện `saveToFile()`

1. Dùng `<filesystem>`: nếu `filePath` có thư mục cha (ví dụ `data/events.txt` → thư mục `data`), gọi `std::filesystem::create_directories(parentPath)` để đảm bảo không lỗi mở file khi thư mục `data/` chưa tồn tại.
2. Mở file tạm `std::string tempPath = filePath + ".tmp";` bằng `std::ofstream ofs(tempPath);`. Nếu `!ofs.is_open()` → trả về `FileStatus::OpenError`.
3. Duyệt từng `DayNode* day = head`:
   - Bỏ qua nếu `day->firstEvent == nullptr` (phòng trường hợp ngày rỗng).
   - Ghi dòng ngày `DD/MM/YYYY` (dùng `std::setfill('0') << std::setw(2)` và `std::setw(4)`).
   - Ghi dòng số lượng sự kiện `countEventsOnDay(day)`.
   - Duyệt từng `EventNode* ev = day->firstEvent`: ghi `HH:MM|content\n`.
4. Kiểm tra `if (!ofs.good())`: đóng file, xóa file tạm, trả về `FileStatus::WriteError`.
5. Đóng file tạm `ofs.close();`, sau đó dùng `std::error_code ec; std::filesystem::rename(tempPath, filePath, ec);` (trên Windows nếu file đích đã tồn tại, `std::filesystem::rename` vẫn ghi đè hoặc dùng `remove` + `rename` có kiểm tra `ec`). Nếu lỗi → trả về `FileStatus::WriteError`.
6. Trả về `FileStatus::Success`.

### Điều kiện hoàn thành

- [ ] Tự tạo được thư mục `data/` nếu chưa có.
- [ ] Ghi đúng định dạng `DD/MM/YYYY`, `count`, `HH:MM|content`.
- [ ] Ghi danh sách rỗng (`head == nullptr`) tạo file rỗng hợp lệ, trả về `FileStatus::Success`.
- [ ] Không để sót file `.tmp` sau khi ghi xong.

---

## Task 3.2 – Triển khai đọc file (`loadFromFile`) & xử lý file lỗi

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 60–90 phút

### Mục tiêu

Khôi phục chính xác danh sách liên kết hai tầng từ `data/events.txt`, đồng thời bảo vệ chương trình khi file không tồn tại hoặc bị sai định dạng (**TC18, TC19, TC22**).

### Các hàm phụ nội bộ nên tách trong `src/FileManager.cpp`

- `bool parseDateLine(const std::string& line, Date& outDate)`:
  - Tách `day`, `month`, `year` theo định dạng `DD/MM/YYYY` (kiểm tra đúng 2 dấu `/`, tất cả là chữ số, và `isValidDate(outDate)`).
- `bool parseEventLine(const std::string& line, Time& outTime, std::string& outContent)`:
  - Tìm vị trí dấu `|` đầu tiên (`pos = line.find('|')`).
  - Phần trước `|` phải là `HH:MM` hợp lệ (`isValidTime(outTime)`).
  - Phần sau `|` là `outContent`, kiểm tra `!isBlankString(outContent)`.

### Hướng thực hiện `loadFromFile()`

1. Kiểm tra file có tồn tại không (`std::filesystem::exists(filePath)`): nếu chưa tồn tại → không báo lỗi nghiêm trọng, giữ `head` nguyên (rỗng), trả về `FileStatus::FileNotFound` (**TC19**).
2. Mở file bằng `std::ifstream ifs(filePath);`. Nếu `!ifs.is_open()` → trả về `FileStatus::OpenError`.
3. Đọc vào một danh sách tạm `DayNode* tempHead = nullptr;` (để nếu file lỗi giữa chừng thì không làm hỏng `head` hiện có):
   - Đọc dòng ngày bằng `std::getline(ifs, line)`. Bỏ qua dòng trống ở cuối file.
   - Gọi `parseDateLine(line, date)` → sai thì `clearList(tempHead)` và trả về `FileStatus::FormatError`.
   - Đọc dòng số lượng `countLine`, chuyển sang `int count` (kiểm tra là số nguyên `>= 1`) → sai thì `clearList(tempHead)` và trả về `FileStatus::FormatError`.
   - Lặp `count` lần: đọc dòng sự kiện bằng `std::getline(ifs, eventLine)` (nếu hết file sớm → `FormatError`), gọi `parseEventLine(...)` → sai thì `clearList(tempHead)` và trả về `FileStatus::FormatError`; đúng thì `insertEvent(tempHead, date, startTime, content)`.
4. Khi đọc hết file thành công: `clearList(head); head = tempHead;` → trả về `FileStatus::Success`.

> **Quy tắc vàng chống mất dữ liệu (TC22):** Khi `loadFromFile()` trả về `FileStatus::FormatError`, `main.cpp` phải báo lỗi cho người dùng và **tắt tự động ghi đè file** cho đến khi dữ liệu lỗi được kiểm tra/sửa, tránh ghi danh sách rỗng đè mất file cũ!

### Điều kiện hoàn thành

- [ ] File chưa tồn tại → trả về `FileStatus::FileNotFound`, không crash.
- [ ] Đọc file hợp lệ → khôi phục đủ ngày, giờ, nội dung (kể cả nội dung có dấu cách hoặc dấu `|`).
- [ ] File sai định dạng (thiếu dòng, sai ngày `31/02/2026`, sai giờ `25:00`, thiếu `|`, count không phải số) → trả về `FileStatus::FormatError` và giải phóng sạch `tempHead`.

---

## Task 3.3 – Viết bộ kiểm thử `test/test_file.cpp`

**Ưu tiên:** Cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 45–60 phút

### Mục tiêu

Kiểm thử độc lập `FileManager` trước khi tích hợp vào giao diện.

### Test case tối thiểu trong `test/test_file.cpp`

| ID | Tình huống kiểm thử | Kết quả mong đợi |
|---|---|---|
| TC01 | `loadFromFile` với file không tồn tại | Trả về `FileNotFound`, `head == nullptr` (TC19) |
| TC02 | `saveToFile` danh sách rỗng rồi `loadFromFile` lại | Đều trả về `Success`, `head == nullptr` |
| TC03 | `saveToFile` nhiều ngày & nhiều sự kiện (có trùng giờ, có dấu cách, có dấu `\|`) rồi `loadFromFile` vào danh sách mới | `Success`, số ngày, số sự kiện, giờ, nội dung khớp 100% (TC18) |
| TC04 | `loadFromFile` file sai định dạng ngày (`31/02/2026`) | Trả về `FormatError`, `head == nullptr` (TC22) |
| TC05 | `loadFromFile` file sai giờ (`25:00\|Test`) | Trả về `FormatError` |
| TC06 | `loadFromFile` file thiếu dấu `\|` | Trả về `FormatError` |
| TC07 | `loadFromFile` file khai báo `count = 3` nhưng chỉ có 1 dòng sự kiện | Trả về `FormatError` |
| TC08 | `loadFromFile` file có dòng count không phải số (`abc`) | Trả về `FormatError` |

*(Dùng thư mục test riêng như `data/test_events.txt` và xóa file test sau khi chạy xong để không ảnh hưởng `data/events.txt` thật.)*

### Lệnh biên dịch & chạy test

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude test/test_file.cpp src/Date.cpp src/LinkedList.cpp src/FileManager.cpp -o test_file.exe
.\test_file.exe
```

### Điều kiện hoàn thành

- [ ] 100% test case trong `test_file.cpp` PASSED, 0 cảnh báo compiler.
- [ ] Đã dọn sạch bộ nhớ (`clearList`) và file test tạm sau khi chạy.

---

## Task 3.4 – Nâng cấp `Calendar` đánh dấu ngày đang chọn `[dd]` và ngày có sự kiện `*`

**Ưu tiên:** Cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 45–60 phút

### Mục tiêu

Nâng cấp khả năng hiển thị lịch theo Wireframe Mục VII của Kế hoạch chiến lược để người dùng nhìn vào bảng lịch biết ngay ngày nào đang chọn và ngày nào có sự kiện.

### Hướng thực hiện

Giữ nguyên `void displayCalendar(int month, int year);` (để không làm hỏng `test/test_calendar.cpp` cũ!), và bổ sung thêm một hàm mới (hoặc overload) trong `Calendar.h` / `Calendar.cpp`:

```cpp
void displayCalendarWithEvents(int month, int year, const Date& selectedDate, DayNode* eventList);
```

- Với mỗi `day` từ `1` đến `daysInCurrentMonth`:
  - Kiểm tra `bool isSelected = (day == selectedDate.day && month == selectedDate.month && year == selectedDate.year);`
  - Kiểm tra `DayNode* d = findDay(eventList, {day, month, year}); bool hasEvent = (d != nullptr && d->firstEvent != nullptr);`
  - Định dạng ô cố định rộng **5 ký tự** (khớp tiêu đề `"  SUN  MON  TUE  WED  THU  FRI  SAT"` hoặc độ rộng đồng nhất 5 ký tự/cột):
    - Bình thường: `"   1 "` / `"  12 "`
    - Có sự kiện: `"   3*"` / `"  12*"`
    - Đang chọn: `"[  1]"` hoặc `" [1] "` / `"[12] "`
    - Đang chọn + có sự kiện: `"[1]* "` / `"[12]*"`
- Thêm dòng chú thích nhỏ ngay dưới lịch: `[*] Day with events   [dd] Selected date`.

### Điều kiện hoàn thành

- [ ] `test/test_calendar.cpp` cũ vẫn biên dịch và pass 100%.
- [ ] Cả 7 cột lịch thẳng hàng dù có dấu `[]` hay `*` (cho cả ngày 1 chữ số lẫn 2 chữ số).

---

## Task 3.5 – Xây dựng `UI` module (`include/UI.h`, `src/UI.cpp`) & điều hướng phím trực tiếp

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 90–120 phút

### Mục tiêu

Tách toàn bộ giao diện hiển thị và xử lý tương tác khỏi `main.cpp` sang `UI` module, đồng thời nâng cấp điều hướng từ menu số sang **phím bấm trực tiếp** bằng `<conio.h>` (`_getch()` trên Windows) đúng yêu cầu **F02, F03**.

### Thiết kế giao diện Sprint 3 (theo Wireframe Mục VII)

```text
==================================================
                 CALENDAR APPLICATION
==================================================
                    DECEMBER 2026

  SUN  MON  TUE  WED  THU  FRI  SAT
            [1]    2    3*   4    5*
    6    7    8    9   10   11   12
   13   14   15   16   17   18   19
   20   21   22   23   24   25   26
   27   28   29   30   31

 [*] Day with events   [dd] Selected date
--------------------------------------------------
 Selected date: 01/12/2026
 Events on 01/12/2026:
  1. 08:00 - Di hoc
  2. 14:00 - Hop nhom
--------------------------------------------------
 [A] Prev Month   [D] Next Month
 [W] Prev Year    [S] Next Year
 [G] Go to Date   [T] Today
 [N] Add Event    [V] View Events by Date
 [Q] Exit
==================================================
```

### Khai báo đề xuất (`include/UI.h`)

```cpp
#pragma once
#include <string>
#include "Date.h"
#include "LinkedList.h"

void clearScreen();
void displayHeader();
void displayMenu();
void displayStatusMessage(const std::string& message);

void handleGoToDate(Date& selectedDate, int& currentMonth, int& currentYear, std::string& statusMsg);
bool handleAddEvent(DayNode*& eventList, const Date& today, std::string& statusMsg);
void handleViewEvents(DayNode* eventList, const Date& today, std::string& statusMsg);

void runApplication(DayNode*& eventList, const std::string& dataFilePath, bool canAutoSave);
```

### Lưu ý kỹ thuật quan trọng khi dùng `_getch()` kết hợp `std::cin`

1. `_getch()` đọc ngay 1 ký tự khi nhấn phím (không cần bấm Enter), dùng `std::toupper(static_cast<unsigned char>(ch))` để không phân biệt chữ hoa/thường (`a` hay `A` đều được).
2. Khi nhấn `A`/`D` (đổi tháng) hoặc `W`/`S` (đổi năm), có thể điều chỉnh `selectedDate` sang ngày 1 của tháng mới (hoặc giữ nguyên ngày nếu hợp lệ) để bảng lịch đồng bộ.
3. Khi nhấn `G`, `N`, `V` (cần nhập liệu): dùng `std::cin` / `std::getline` như Sprint 2 (có xử lý `cin.clear()` + `cin.ignore()`), sau đó lưu thông báo kết quả vào `statusMsg` để hiển thị sau khi `clearScreen()`!
4. Sau khi `handleAddEvent()` trả về `true` (thêm thành công) và `canAutoSave == true`, gọi ngay `saveToFile(eventList, dataFilePath)` để lưu xuống ổ đĩa (**BR11**).
5. Khi nhấn `V` (xem sự kiện 1 ngày bất kỳ), in kết quả và dừng nhẹ (`Press any key to continue...` với `_getch()`) trước khi xóa màn hình để người dùng kịp đọc.

### Điều kiện hoàn thành

- [ ] Điều hướng tháng/năm mượt bằng phím `A`, `D`, `W`, `S` không cần bấm Enter.
- [ ] Nhập sai kiểu dữ liệu ở `G`, `N`, `V` không treo chương trình.
- [ ] Thông báo kết quả / lỗi hiển thị rõ ràng, không bị `clearScreen()` xóa mất trước khi đọc.

---

## Task 3.6 – Tích hợp 6 module vào `main.cpp` & kiểm thử luồng MVP

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 60–90 phút

### Mục tiêu

Hoàn thiện `main.cpp` gọn gàng theo đúng luồng khởi động – vận hành – dọn dẹp của Mục VI Kế hoạch chiến lược, kiểm thử toàn bộ luồng MVP và đẩy lên GitHub.

### Luồng chuẩn của `main.cpp`

```cpp
int main() {
    const std::string dataFilePath = "data/events.txt";
    DayNode* eventList = nullptr;
    Date today = getCurrentDate();

    FileStatus loadStatus = loadFromFile(eventList, dataFilePath);
    bool canAutoSave = true;

    if (loadStatus == FileStatus::FormatError || loadStatus == FileStatus::OpenError) {
        std::cout << "[WARNING] Data file is corrupted or cannot be opened!\n";
        std::cout << "Auto-save is disabled to protect your existing file.\n";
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
```

### Lệnh biên dịch toàn bộ 6 module

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude main.cpp src/Date.cpp src/Calendar.cpp src/LinkedList.cpp src/EventManager.cpp src/FileManager.cpp src/UI.cpp -o calendar.exe
.\calendar.exe
```

### Checklist kiểm thử luồng MVP (End-to-End)

- [ ] **Lần chạy đầu (chưa có `data/events.txt`):** Khởi động bình thường, danh sách rỗng, không báo lỗi (TC19).
- [ ] **Thêm sự kiện hôm nay & ngày tương lai:** Thấy dấu `*` xuất hiện trên lịch, file `data/events.txt` tự động được tạo đúng định dạng.
- [ ] **Tắt chương trình (`Q`) và mở lại `.\calendar.exe`:** Sự kiện vẫn còn nguyên, hiển thị đúng dưới lịch (TC18).
- [ ] **Chỉnh tay 1 ngày cũ > 365 ngày trong `data/events.txt` rồi mở lại app:** Sự kiện quá hạn tự động bị xóa và cập nhật lại vào `data/events.txt` (TC15).
- [ ] **Chỉnh tay nội dung hỏng trong `data/events.txt` rồi mở lại app:** Hiện cảnh báo lỗi định dạng, không crash, không ghi đè file hỏng (TC22).
- [ ] **Điều hướng phím `A`, `D`, `W`, `S`, `T`, `G`, `N`, `V`, `Q`:** Hoạt động mượt, không lặp vô hạn khi nhập sai.
- [ ] **Chạy lại toàn bộ 5 bộ unit test** (`test_date`, `test_calendar`, `test_linked_list`, `test_event`, `test_file`) đều 100% PASSED.
- [ ] Cập nhật `.gitignore` (thêm `*.tmp` nếu cần) và push commit chốt Sprint 3 lên GitHub.

---

# 5. Kế hoạch thời gian Sprint 3 (3 ngày)

| Buổi | Task | Kết quả cuối buổi |
|---|---|---|
| Ngày 8 – 21/12 | Task 3.1, Task 3.2, Task 3.3 | Hoàn thành `FileManager` (`saveToFile`, `loadFromFile`), pass 100% `test_file.exe` |
| Ngày 9 – 22/12 | Task 3.4, Task 3.5 | Lịch đánh dấu `[dd]` và `*`; có `UI` module với điều hướng phím `_getch()` |
| Ngày 10 – 23/12 | Task 3.6 | Tích hợp 6 module vào `main.cpp`, pass toàn bộ kiểm thử MVP & push GitHub |

---

# 6. Quy trình Git đề xuất trong Sprint 3

```text
feat(file): implement FileManager saveToFile and loadFromFile
test(file): add FileManager unit tests (TC18, TC19, TC22)
feat(calendar): highlight selected date and event days on calendar
feat(ui): extract UI module with keyboard navigation
feat(app): integrate all 6 modules for Sprint 3 MVP
```

---

# 7. Rủi ro và lưu ý kỹ thuật đặc thù Sprint 3

| Rủi ro | Hậu quả | Cách phòng tránh |
|---|---|---|
| Mở `data/events.txt` khi thư mục `data/` chưa tồn tại | `ofstream` mở thất bại, không lưu được file | Luôn gọi `std::filesystem::create_directories()` trước khi mở file ghi |
| Ghi đè file gốc khi file đang bị hỏng định dạng | Mất sạch dữ liệu gốc của người dùng (vi phạm TC22) | Đặt cờ `canAutoSave = false` khi `loadFromFile` trả về `FormatError` |
| Phím mũi tên trên Windows trả về 2 byte (`0` hoặc `224` + mã phím) | Nhấn phím mũi tên làm chạy nhầm nhánh khác | Nếu dùng phím chữ `A/D/W/S` thì bỏ qua byte thứ 2 khi `ch == 0 \|\| ch == 224` (hoặc hỗ trợ luôn cả phím mũi tên) |
| Xóa màn hình (`system("cls")`) ngay sau khi in thông báo | Người dùng không kịp thấy thông báo lỗi/thành công | Lưu thông báo vào biến `statusMsg` và in lại sau `clearScreen()` |
| Nội dung sự kiện có dấu cách hoặc dấu `\|` | Đọc lại bị mất chữ | Ghi `HH:MM\|content`, đọc bằng `getline` và tách tại `find('\|')` đầu tiên |

---

# 8. Tiêu chí đánh giá Sprint 3 (MVP)

| Hạng mục | Trọng số |
|---|---:|
| `FileManager` đọc/ghi chính xác & xử lý file lỗi an toàn | 35% |
| Kiến trúc 6 module sạch (`FileManager`, `UI`, `main` gọn) | 20% |
| Hiển thị lịch đánh dấu `[dd]`, `*` & điều hướng bằng phím | 20% |
| Kiểm thử `test_file.cpp` & kiểm thử MVP end-to-end | 15% |
| Biên dịch 0 cảnh báo & quản lý Git sạch | 10% |
| **Tổng** | **100%** |

---

## Nhật ký cập nhật Sprint 3

| Ngày | Nội dung cập nhật | Trạng thái |
|---|---|---|
| 21/12/2026 | Hoàn thành Sprint 2; lập kế hoạch chi tiết Sprint 3 (MVP) | Sẵn sàng bắt đầu Task 3.1 |

> Cập nhật bảng này sau mỗi buổi làm việc để theo dõi tiến độ thực tế.
