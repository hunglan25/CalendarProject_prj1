# SPRINT 4 – HOÀN THIỆN SẢN PHẨM, MỞ RỘNG TÍNH NĂNG & CHUẨN BỊ BẢO VỆ

> **Dự án:** Calendar Project – Project 16 (C++17 Console Application)  
> **Chủ dự án:** Cá nhân  
> **Thời gian dự kiến:** 24/12/2026 – 27/12/2026 (4 ngày làm việc – tương ứng Ngày 11–14 trong kế hoạch chiến lược; có thể điều chỉnh theo tiến độ thực tế)  
> **Trạng thái đầu vào:** Sprint 3 (MVP) đã hoàn thành; toàn bộ 6 module (`Date`, `Calendar`, `LinkedList`, `EventManager`, `FileManager`, `UI`) biên dịch 0 cảnh báo và cả 5 bộ unit test đạt **146/146 PASSED**.

---

## 1. Mục tiêu Sprint 4

Đưa sản phẩm từ mức **MVP (đủ chức năng bắt buộc)** lên mức **hoàn chỉnh, chuyên nghiệp, sẵn sàng nộp bài và bảo vệ**:

1. Hoàn thiện 2 chức năng mở rộng giá trị nhất: **Sửa sự kiện (`F12`)** và **Xóa sự kiện thủ công (`F13`)**, tự động cập nhật lại `data/events.txt`.
2. Nâng cấp trải nghiệm giao diện Console với **màu sắc ANSI** dễ nhìn, nổi bật ngày đang chọn, ngày có sự kiện, cuối tuần và thông báo trạng thái.
3. Mở rộng unit test cho `editEvent` / `removeEvent` và thực hiện nghiệm thu toàn bộ **22 Test Case (TC01–TC22)** trong Kế hoạch chiến lược.
4. Chuẩn hóa & tối ưu mã nguồn toàn dự án (0 cảnh báo `-Wall -Wextra -pedantic`, bỏ `#include <bits/stdc++.h>` còn sót trong các file test cũ, kiểm tra rò rỉ bộ nhớ).
5. Viết **`README.md`** hoàn chỉnh và chuẩn bị **kịch bản demo + câu hỏi vấn đáp** cho buổi bảo vệ dự án.

### 1.1. Phạm vi Sprint 4 (đối chiếu Kế hoạch chiến lược)

| Mã | Hạng mục | Chi tiết triển khai |
|---|---|---|
| F12 | Sửa sự kiện | Cho phép sửa giờ bắt đầu và/hoặc nội dung sự kiện, tự sắp xếp lại đúng thứ tự giờ |
| F13 | Xóa sự kiện thủ công | Cho phép chọn số thứ tự sự kiện để xóa (có xác nhận `Y/N`), tự xóa `DayNode` rỗng |
| F14 | Sắp xếp sự kiện | Đảm bảo sự kiện vẫn giữ đúng thứ tự giờ tăng dần sau khi sửa giờ |
| UI/UX | Giao diện & màu sắc | Hỗ trợ màu ANSI trên Windows Console, giữ thẳng tuyệt đối 7 cột lịch |
| QA | Kiểm thử toàn hệ thống | Mở rộng `test_event.cpp`, chạy đủ TC01–TC22, rà soát memory & warning |
| Docs | `README.md` & Demo | Hướng dẫn build/run/test, kiến trúc 6 module, kịch bản demo 5–7 phút |

---

## 2. Trạng thái dự án đầu Sprint 4

| Hạng mục | Trạng thái | Ghi chú |
|---|---|---|
| 6 module cốt lõi (`Date`, `Calendar`, `LinkedList`, `EventManager`, `FileManager`, `UI`) | ✅ Hoàn thành MVP | Biên dịch 0 lỗi, 0 cảnh báo |
| 5 bộ unit test (`test_date`, `test_calendar`, `test_linked_list`, `test_event`, `test_file`) | ✅ 146/146 PASSED | `test_date.cpp` & `test_calendar.cpp` còn dùng `<bits/stdc++.h>` |
| Sửa & xóa sự kiện từ menu (`[E]`, `[R]`) | ⬜ Chưa làm | Trọng tâm Ngày 11 |
| Màu sắc giao diện Console | ⬜ Chưa làm | Trọng tâm Ngày 12 |
| `README.md` & kịch bản Demo bảo vệ | ⬜ Chưa làm | Trọng tâm Ngày 14 |

---

# 3. Danh sách Task chi tiết

## Task 4.1 – Triển khai `editEvent()` và `removeEvent()` trong `EventManager`

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 60–90 phút

### Mục tiêu

Bổ sung logic nghiệp vụ cho **sửa sự kiện (`F12`)** và **xóa sự kiện thủ công (`F13`)** vào `include/EventManager.h` và `src/EventManager.cpp`.

### Cập nhật khai báo (`include/EventManager.h`)

1. Bổ sung giá trị `NotFound` vào `enum class EventStatus`:
   ```cpp
   enum class EventStatus {
       Success,
       InvalidDate,
       InvalidTime,
       EmptyContent,
       TooFarInPast,
       TooFarInFuture,
       OutOfViewRange,
       NotFound
   };
   ```
2. Khai báo thêm 2 hàm:
   ```cpp
   EventStatus editEvent(DayNode*& head, const Date& date, int eventIndex,
                         const Time& newStartTime, const std::string& newContent);

   EventStatus removeEvent(DayNode*& head, const Date& date, int eventIndex);
   ```

### Hướng thực hiện

- **`removeEvent(head, date, eventIndex)`:**
  1. Kiểm tra `!isValidDate(date)` → trả về `EventStatus::InvalidDate`.
  2. Gọi `deleteEvent(head, date, eventIndex)` từ `LinkedList`:
     - Nếu trả về `false` (ngày không có sự kiện hoặc `eventIndex` ngoài phạm vi) → trả về `EventStatus::NotFound`.
     - Nếu trả về `true` → trả về `EventStatus::Success` (tự động xóa `DayNode` nếu đó là sự kiện cuối cùng của ngày).
- **`editEvent(head, date, eventIndex, newStartTime, newContent)`:**
  1. Kiểm tra `!isValidDate(date)` → `InvalidDate`.
  2. Kiểm tra `!isValidTime(newStartTime)` → `InvalidTime`.
  3. Kiểm tra `isBlankString(newContent)` → `EmptyContent`.
  4. Kiểm tra `DayNode* day = findDay(head, date);` và `eventIndex >= 1 && eventIndex <= countEventsOnDay(day)`: nếu không hợp lệ → `EventStatus::NotFound`.
  5. **Mẹo giữ đúng thứ tự giờ tăng dần (`F14`) mà không phải viết lại thuật toán sắp xếp:**
     - Gọi `deleteEvent(head, date, eventIndex);` để gỡ nút cũ.
     - Gọi `insertEvent(head, date, newStartTime, newContent);` để chèn lại vào đúng vị trí theo `newStartTime`!
     - Trả về `EventStatus::Success`.

### Điều kiện hoàn thành

- [ ] Sửa giờ sự kiện từ `20:00` thành `07:00` → sự kiện tự động nhảy lên đầu danh sách ngày đó.
- [ ] Sửa với giờ sai (`25:00`) hoặc nội dung rỗng (`"   "`) → từ chối và **không làm mất sự kiện cũ**.
- [ ] Xóa sự kiện duy nhất của một ngày → `DayNode` đó tự động biến mất (dấu `*` trên lịch biến mất theo).

---

## Task 4.2 – Tích hợp `[E] Edit Event` và `[R] Remove Event` vào `UI` module

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 60–90 phút

### Mục tiêu

Hoàn thiện trọn vẹn menu như Wireframe Mục VII trong Kế hoạch chiến lược, cho phép người dùng sửa và xóa sự kiện trực tiếp từ giao diện Console và tự động lưu xuống `data/events.txt`.

### Cập nhật `include/UI.h` & `src/UI.cpp`

1. Thêm vào `displayMenu()`:
   ```text
    [A] Prev Month   [D] Next Month
    [W] Prev Year    [S] Next Year
    [G] Go to Date   [T] Today
    [N] Add Event    [V] View Events by Date
    [E] Edit Event   [R] Remove Event
    [Q] Exit
   ```
2. Khai báo & triển khai 2 hàm mới trong `UI.h` / `UI.cpp`:
   ```cpp
   bool handleEditEvent(DayNode*& eventList, const Date& selectedDate, const Date& today, std::string& statusMsg);
   bool handleRemoveEvent(DayNode*& eventList, const Date& selectedDate, const Date& today, std::string& statusMsg);
   ```
   - **Luồng `handleEditEvent`:**
     - Hỏi người dùng nhập ngày cần sửa (hoặc dùng trực tiếp `selectedDate` / cho nhập `dd mm yyyy`).
     - Gọi `showEventsByDate(eventList, targetDate, today)` để hiển thị danh sách có đánh số `1., 2., ...` — nếu ngày chưa có sự kiện (`findDay == nullptr`) thì gán `statusMsg = "No events to edit on this date."` và trả về `false`.
     - Nhập số thứ tự `eventIndex`, giờ mới (`hh mm`), nội dung mới (`getline`).
     - Gọi `editEvent(...)`, cập nhật `statusMsg`, trả về `true` nếu `Success`.
   - **Luồng `handleRemoveEvent`:**
     - Tương tự, hiển thị danh sách sự kiện của ngày cần xóa.
     - Nhập `eventIndex` cần xóa.
     - Hỏi xác nhận `Are you sure you want to delete this event? (Y/N): ` (chống xóa nhầm!).
     - Nếu `Y` → gọi `removeEvent(...)`, cập nhật `statusMsg`, trả về `true` nếu `Success`.
3. Trong `runApplication()`:
   - Thêm nhánh `case 'E':` và `case 'R':` gọi 2 hàm trên; khi trả về `true` và `canAutoSave == true` → gọi ngay `saveToFile(eventList, dataFilePath)`.

### Điều kiện hoàn thành

- [ ] Nhấn `E` sửa sự kiện → giao diện cập nhật ngay và tắt mở lại app vẫn giữ dữ liệu mới.
- [ ] Nhấn `R` chọn `N` → hủy xóa an toàn; chọn `Y` → xóa sự kiện và cập nhật file `data/events.txt`.
- [ ] Nhập chữ hoặc `eventIndex` ngoài phạm vi → báo lỗi gọn qua `statusMsg`, không crash.

---

## Task 4.3 – Nâng cấp giao diện với màu sắc ANSI Console

**Ưu tiên:** Trung bình  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 60–90 phút

### Mục tiêu

Làm giao diện Console trực quan, sinh động và dễ đọc hơn khi demo bảo vệ mà **không làm lệch cột bảng lịch**.

### Kỹ thuật bật màu ANSI trên Windows (C++17)

Trên Windows 10/11 (PowerShell & Windows Terminal), ANSI escape codes hoạt động rất tốt; để chắc chắn chạy được cả trên `cmd.exe` cũ, viết một hàm khởi tạo nhỏ trong `UI.cpp` (gọi 1 lần ở đầu `main.cpp` hoặc `runApplication()`):

```cpp
#ifdef _WIN32
#include <windows.h>
void enableAnsiColors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
#endif
```

### Quy ước bảng màu đề xuất (tinh tế, dễ nhìn)

| Thành phần | Mã ANSI | Màu hiển thị |
|---|---|---|
| Khung viền & tiêu đề `CALENDAR APPLICATION`, `MONTH YEAR` | `\033[1;36m` | Cyan đậm |
| Cột Chủ nhật (`SUN`) | `\033[31m` | Đỏ nhạt |
| Cột Thứ bảy (`SAT`) | `\033[33m` | Vàng nhạt |
| Ngày đang chọn `[dd]` | `\033[1;32m` | Xanh lá đậm |
| Dấu `*` (ngày có sự kiện) | `\033[1;35m` | Tím/Hồng đậm (hoặc vàng sáng `\033[1;33m`) |
| `[STATUS]` thành công | `\033[32m` | Xanh lá |
| `[STATUS]` lỗi / cảnh báo | `\033[31m` | Đỏ |
| Reset về màu mặc định | `\033[0m` | Mặc định terminal |

### Lưu ý cực kỳ quan trọng tránh lệch cột!

> **Không được** truyền chuỗi đã gắn mã màu ANSI vào `std::setw(6)` (vì `std::setw` đếm cả các ký tự ẩn `\033[1;32m` làm hỏng căn lề!).  
> **Cách đúng:** Tính trước số dấu cách padding dựa trên độ dài chuỗi hiển thị thật (`int pad = 6 - static_cast<int>(cell.length());`), in `std::string(pad, ' ')` **trước**, rồi mới in `colorCode + cell + COLOR_RESET`!

### Điều kiện hoàn thành

- [ ] Màu hiển thị rõ ràng trên PowerShell / Windows Terminal.
- [ ] 7 cột lịch thẳng tắp 100% ở mọi tháng, kể cả khi có `[21]*`, `3*`, `SUN`, `SAT`.
- [ ] Luôn reset `\033[0m` sau mỗi phần tử màu (không bị lem màu ra terminal sau khi thoát app).

---

## Task 4.4 – Mở rộng Unit Test & kiểm thử toàn diện hệ thống (TC01–TC22)

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 60–90 phút

### Mục tiêu

Bổ sung unit test cho các chức năng mới của Sprint 4 và nghiệm thu toàn bộ **22 Test Case (TC01–TC22)** trong Mục XI của Kế hoạch chiến lược.

### Việc cần làm

1. **Mở rộng `test/test_event.cpp`** (thêm TC21–TC28):
   - `editEvent` đổi nội dung giữ nguyên giờ → `Success`.
   - `editEvent` đổi giờ từ muộn sang sớm (`20:00` → `07:00`) → tự sắp xếp lại lên đầu danh sách.
   - `editEvent` với giờ sai (`25:00`), nội dung rỗng (`"  "`), `eventIndex` sai (`0`, `99`) → trả về đúng lỗi và **không làm mất dữ liệu gốc**.
   - `removeEvent` xóa sự kiện hợp lệ → `Success`, giảm `countEventsOnDay`.
   - `removeEvent` xóa sự kiện duy nhất của ngày → tự xóa `DayNode`.
   - `removeEvent` với ngày sai / `eventIndex` sai → `InvalidDate` / `NotFound`.
2. **Chuẩn hóa 2 file test cũ (`test/test_date.cpp`, `test/test_calendar.cpp`):**
   - Thay `#include <bits/stdc++.h>` bằng `#include <iostream>`, `#include <string>` để toàn bộ dự án 100% chuẩn C++17 (0 phụ thuộc header không chuẩn).
3. **Chạy lại toàn bộ 5 bộ test & kiểm thử tay bảng TC01–TC22** (Kế hoạch chiến lược Mục XI):
   - Lập bảng nghiệm thu TC01–TC22 (ghi rõ `PASSED` cho từng case).

### Điều kiện hoàn thành

- [ ] Cả 5 bộ test (`test_date`, `test_calendar`, `test_linked_list`, `test_event`, `test_file`) biên dịch `-std=c++17 -Wall -Wextra -pedantic` 0 cảnh báo, 100% PASSED.
- [ ] Toàn bộ 22/22 test case trong Kế hoạch chiến lược đều đạt.

---

## Task 4.5 – Rà soát chất lượng mã nguồn & quản lý bộ nhớ

**Ưu tiên:** Cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 45–60 phút

### Mục tiêu

Đảm bảo mã nguồn sạch, nhất quán, không có warning, không rò rỉ bộ nhớ và cấu trúc Git gọn gàng trước khi nộp bài.

### Checklist rà soát

- [ ] Không có file nào dùng `#include <bits/stdc++.h>`.
- [ ] Không có `using namespace std;` trong bất kỳ file `.h` nào (`include/*.h`).
- [ ] Mọi `new DayNode` / `new EventNode` đều có đường `delete` tương ứng trong `clearEventsOfDay`, `deleteEvent`, `deleteDay`, `removeExpiredEvents`, `clearList`.
- [ ] `main.cpp` luôn gọi `clearList(eventList)` trước `return 0;`.
- [ ] Biên dịch bản hoàn chỉnh với `-std=c++17 -Wall -Wextra -pedantic -O2`: **0 lỗi, 0 cảnh báo**.
- [ ] Kiểm tra `git status`: không có file `.exe`, `.o`, `.out`, `.tmp` hay file test rác trong repo.

---

## Task 4.6 – Viết `README.md` hoàn chỉnh & chuẩn bị kịch bản Demo bảo vệ

**Ưu tiên:** Rất cao  
**Trạng thái:** ⬜ Chưa bắt đầu  
**Thời lượng tham khảo:** 60–90 phút

### Mục tiêu

Hoàn thiện tài liệu dự án chuyên nghiệp trên GitHub (`README.md`) và chuẩn bị sẵn kịch bản + dữ liệu mẫu để buổi bảo vệ trước giảng viên diễn ra trôi chảy.

### Nội dung cần có trong `README.md`

1. **Giới thiệu dự án:** Tên đề tài (Project 16 – Calendar Application), ngôn ngữ C++17, mục tiêu.
2. **Danh sách tính năng đã hoàn thiện:** Đầy đủ F01–F14 (hiển thị lịch 7 cột, điều hướng phím `A/D/W/S` & mũi tên, đánh dấu `[dd]` & `*`, danh sách liên kết 2 tầng, thêm/xem/sửa/xóa sự kiện, giới hạn thời gian `-365 / +365 / +1095`, tự động xóa quá hạn, lưu/đọc file an toàn `data/events.txt`, màu sắc ANSI).
3. **Kiến trúc hệ thống (6 module) & sơ đồ cấu trúc dữ liệu (`DayNode` → `EventNode`).**
4. **Cấu trúc thư mục dự án.**
5. **Hướng dẫn biên dịch & chạy trên Windows (PowerShell):**
   - Lệnh build `calendar.exe` (1 dòng G++).
   - Lệnh build & chạy 5 bộ unit test.
6. **Bảng phím tắt điều khiển & định dạng file `data/events.txt`.**

### Kịch bản Demo bảo vệ (5–7 phút)

1. **Phút 1 – Giới thiệu kiến trúc:** Mở sơ đồ 6 module và cấu trúc `DayNode` → `EventNode` trong `README.md`.
2. **Phút 2 – Demo lịch & điều hướng:** Chạy `.\calendar.exe`, lướt tháng/năm bằng phím mũi tên & `A/D/W/S`, thử `02/2024` (29 ngày nhuận) và `02/1900` (28 ngày), nhảy ngày bằng `G` và quay về hôm nay bằng `T`.
3. **Phút 3–4 – Demo sự kiện & quy tắc nghiệp vụ:**
   - Thêm 2 sự kiện cho hôm nay (cố tình nhập giờ muộn trước, giờ sớm sau → cho thấy tự sắp xếp tăng dần & hiện dấu `*`).
   - Thử nhập sai giờ (`25:00`), thử thêm sự kiện sau > 3 năm (`+1096` ngày) → bị chặn đúng quy tắc.
   - Demo sửa giờ sự kiện (`E`) → tự đổi vị trí; demo xóa sự kiện (`R`) có xác nhận `Y/N`.
4. **Phút 5 – Demo lưu trữ file & tự động xóa quá hạn:**
   - Mở `data/events.txt` cho giảng viên xem định dạng.
   - Thoát (`Q`) và mở lại `.\calendar.exe` → dữ liệu còn nguyên.
   - (Tùy chọn) Thêm 1 ngày cũ > 365 ngày vào `data/events.txt`, mở lại app → tự động bị xóa sạch!
5. **Phút 6 – Demo Unit Test:** Chạy nhanh 5 file test cho thấy 100% PASSED.

### Câu hỏi vấn đáp thường gặp (nên ôn trước)

- Tại sao dùng danh sách liên kết **2 tầng** (`DayNode` → `EventNode`) thay vì 1 danh sách đơn hoặc mảng?
- Tại sao `findOrInsertDay`, `deleteDay`, `clearList` phải truyền `DayNode*& head` (tham chiếu con trỏ) còn `findDay` chỉ cần `DayNode* head`?
- Làm thế nào tính thứ trong tuần và khoảng cách ngày chính xác qua các năm nhuận (`1900`, `2000`, `2024`)?
- Khi xóa một `DayNode`, làm thế nào để không bị rò rỉ bộ nhớ (memory leak)?
- Cơ chế ghi file tạm `.tmp` và `canAutoSave = false` khi `FormatError` giải quyết rủi ro gì?

---

# 4. Kế hoạch thời gian Sprint 4 (4 ngày)

| Buổi | Task | Kết quả cuối buổi |
|---|---|---|
| Ngày 11 – 24/12 | Task 4.1, Task 4.2 | Hoàn thành `editEvent`, `removeEvent` và menu `[E]`, `[R]` tự lưu file |
| Ngày 12 – 25/12 | Task 4.3, bắt đầu Task 4.4 | Giao diện có màu sắc ANSI đẹp, thẳng cột; bắt đầu mở rộng `test_event.cpp` |
| Ngày 13 – 26/12 | Hoàn thành Task 4.4, Task 4.5 | Pass 100% 5 bộ test & 22/22 TC chiến lược; code sạch 0 warning, 0 `<bits/stdc++.h>` |
| Ngày 14 – 27/12 | Task 4.6 | Hoàn thiện `README.md`, chuẩn bị dữ liệu mẫu, chạy thử kịch bản Demo & push tag `v1.0` |

---

# 5. Quy trình Git đề xuất trong Sprint 4

```text
feat(event): implement editEvent and removeEvent
feat(ui): add Edit Event and Remove Event menu handlers
style(ui): add ANSI color theme for calendar and status messages
test(event): add unit tests for editEvent and removeEvent
refactor: replace bits/stdc++.h with standard C++17 headers in tests
docs: add comprehensive README.md for Project 16
```

Sau commit cuối cùng, gắn tag phiên bản hoàn thiện:
```powershell
git tag -a v1.0 -m "Release v1.0 - Complete Calendar Application (Project 16)"
git push origin main --tags
```

---

# 6. Tiêu chí hoàn thành toàn dự án (Definition of Done)

- [ ] Đạt 100% yêu cầu bắt buộc (**F01–F11**, **BR01–BR11**) và chức năng mở rộng (**F12–F14**).
- [ ] Giao diện màu sắc đẹp, thẳng cột, điều hướng phím mượt.
- [ ] 5 bộ unit test pass 100%, 22/22 test case chiến lược đạt.
- [ ] Biên dịch 0 lỗi, 0 cảnh báo với `-std=c++17 -Wall -Wextra -pedantic`.
- [ ] Có `README.md` rõ ràng, repo GitHub sạch, đã gắn tag `v1.0`.

---

## Nhật ký cập nhật Sprint 4

| Ngày | Nội dung cập nhật | Trạng thái |
|---|---|---|
| 22/12/2026 | Hoàn thành Sprint 3 (MVP); lập kế hoạch chi tiết Sprint 4 | Sẵn sàng bắt đầu Task 4.1 |

> Cập nhật bảng này sau mỗi buổi làm việc để theo dõi tiến độ thực tế.
