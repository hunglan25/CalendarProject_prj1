# Calendar Application – Project 16 (C++17)

## 1. Giới thiệu dự án

**Calendar Application (Project 16)** là ứng dụng quản lý lịch và sự kiện ghi nhớ chạy trên Console, được phát triển bằng **C++17** (trình biên dịch G++ trên Windows).

Dự án tập trung vận dụng các kỹ thuật lập trình cốt lõi trong C++:
- Tổ chức mã nguồn theo kiến trúc đa module tách biệt `.h` / `.cpp`.
- Thuật toán xử lý ngày tháng theo lịch Gregory (năm nhuận, thứ trong tuần, khoảng cách ngày).
- Cấu trúc dữ liệu **danh sách liên kết đơn hai tầng** (`DayNode` → `EventNode`) và quản lý bộ nhớ động (`new` / `delete`) an toàn.
- Đọc/ghi file văn bản an toàn qua file tạm (`<fstream>`, `<filesystem>`).
- Giao diện Console trực quan hỗ trợ màu sắc ANSI và điều hướng bàn phím trực tiếp (`<conio.h>`).

---

## 2. Danh sách tính năng đã hoàn thiện

Ứng dụng đáp ứng đầy đủ **100% yêu cầu bắt buộc (F01–F11, BR01–BR11)** và **chức năng mở rộng (F12–F14)**:

- **Lịch & Điều hướng (F01–F03):**
  - Hiển thị lịch tháng dạng bảng 7 cột (`SUN` – `SAT`), xử lý chính xác năm nhuận (`1900`, `2000`, `2024`,...).
  - Đánh dấu ngày đang chọn `[dd]` (màu xanh lá), ngày có sự kiện `*` (màu tím hồng), Chủ nhật (đỏ), Thứ bảy (vàng).
  - Điều hướng tháng/năm trực tiếp bằng phím `A`/`D`/`W`/`S` hoặc 4 phím mũi tên (`← → ↑ ↓`), nhảy nhanh tới ngày bất kỳ (`G`) và quay về hôm nay (`T`).
- **Quản lý sự kiện bằng danh sách liên kết hai tầng (F04, F05, F12–F14):**
  - Lưu nhiều sự kiện trong cùng một ngày (kể cả trùng giờ), tự động sắp xếp ngày tăng dần và sự kiện trong ngày theo giờ bắt đầu tăng dần (`00:00` – `23:59`).
  - Thêm sự kiện (`N`), xem sự kiện mặc định của ngày đang chọn/hôm nay (`F08`), tra cứu sự kiện theo ngày (`V`).
  - Sửa sự kiện (`E`) có tự động sắp xếp lại khi đổi giờ; xóa sự kiện thủ công (`R`) có bước xác nhận `Y/N` và tự động dọn `DayNode` rỗng.
- **Quy tắc nghiệp vụ thời gian (F09–F11, BR08–BR10):**
  - Tự động xóa các sự kiện cũ hơn ngày hiện hành quá **1 năm (365 ngày)** khi khởi động và trong quá trình chạy.
  - Cho phép tra cứu sự kiện trong phạm vi **±1 năm (±365 ngày)** quanh ngày hiện hành.
  - Chặn tạo sự kiện ở tương lai quá **3 năm (1095 ngày)** hoặc quá khứ đã quá hạn (> 365 ngày).
- **Lưu trữ dữ liệu an toàn (F06, F07, BR11):**
  - Tự động đọc `data/events.txt` khi mở chương trình và tự động lưu ngay sau mỗi thao tác thêm/sửa/xóa hoặc dọn sự kiện quá hạn.
  - Ghi file an toàn qua file tạm `.tmp` rồi đổi tên thay thế; tự phát hiện file sai định dạng và tắt tự động ghi đè để bảo vệ dữ liệu gốc.

---

## 3. Kiến trúc hệ thống & Cấu trúc dữ liệu

### 3.1. Kiến trúc 6 module

```text
                     CALENDAR APPLICATION
                              │
                          main.cpp
                              │
       ┌───────────┬──────────┼──────────┬────────────┐
       │           │          │          │            │
     Date      Calendar     Event       File         UI
    Module      Module     Manager     Manager     Module
       │                      │
       │                 LinkedList
       │                      │
  Xử lý ngày             Danh sách liên
  tháng, năm              kết hai tầng
```

| Module | File | Trách nhiệm chính |
|---|---|---|
| **Date** | `Date.h` / `Date.cpp` | Kiểm tra năm nhuận, số ngày trong tháng, hợp lệ ngày, `dateToDays`, `daysBetween`, `getDayOfWeek`, `getCurrentDate`, `compareDate` |
| **Calendar** | `Calendar.h` / `Calendar.cpp` | Hiển thị lịch 7 cột (`displayCalendar`, `displayCalendarWithEvents` có màu ANSI, `[dd]`, `*`), điều hướng tháng/năm |
| **LinkedList** | `LinkedList.h` / `LinkedList.cpp` | Cấu trúc `Time`, `EventNode`, `DayNode`; tìm/chèn/xóa nút có thứ tự; đếm nút và giải phóng bộ nhớ `clearList` |
| **EventManager** | `EventManager.h` / `EventManager.cpp` | Nghiệp vụ `addEvent`, `editEvent`, `removeEvent`, `showEventsByDate`, `showTodayEvents`, `removeExpiredEvents` và các quy tắc `-365 / +365 / +1095` |
| **FileManager** | `FileManager.h` / `FileManager.cpp` | Đọc/ghi `data/events.txt` an toàn qua file tạm, kiểm tra định dạng nghiêm ngặt |
| **UI** | `UI.h` / `UI.cpp` | Bật màu ANSI, hiển thị giao diện, điều hướng phím `_getch()`, xử lý nhập liệu an toàn và vòng lặp `runApplication` |

### 3.2. Cấu trúc dữ liệu danh sách liên kết hai tầng

```text
head
 │
 ▼
[01/12/2026] ──────► [03/12/2026] ──────► [05/12/2026] ──► nullptr
 │                    │                    │
 ▼                    ▼                    ▼
[08:00 - Di hoc]     [07:00 - Thi]        [09:00 - Hop nhom]
 │                    │                    │
 ▼                    ▼                    ▼
[14:30 - Hop nhom]   [15:00 - Doc sach]   nullptr
 │                    │
 ▼                    ▼
[20:00 - On bai]     nullptr
 │
 ▼
nullptr
```

- **Tầng 1 (`DayNode`):** Quản lý các ngày có sự kiện theo thứ tự ngày tăng dần (không cấp phát cho ngày trống).
- **Tầng 2 (`EventNode`):** Quản lý các sự kiện trong cùng một ngày theo thứ tự `startTime` tăng dần.

---

## 4. Cấu trúc thư mục dự án

```text
CalendarProject_Prj1/
├── include/
│   ├── Date.h
│   ├── Calendar.h
│   ├── LinkedList.h
│   ├── EventManager.h
│   ├── FileManager.h
│   └── UI.h
├── src/
│   ├── Date.cpp
│   ├── Calendar.cpp
│   ├── LinkedList.cpp
│   ├── EventManager.cpp
│   ├── FileManager.cpp
│   └── UI.cpp
├── test/
│   ├── test_date.cpp
│   ├── test_calendar.cpp
│   ├── test_linked_list.cpp
│   ├── test_event.cpp
│   └── test_file.cpp
├── data/
│   └── events.txt          (tự động tạo khi thêm sự kiện)
├── main.cpp
├── .gitignore
└── README.md
```

---

## 5. Hướng dẫn cài đặt, biên dịch & chạy (Windows PowerShell)

**Yêu cầu:**
- **Git** (để clone mã nguồn).
- Trình biên dịch **`g++`** hỗ trợ chuẩn **C++17** (đã kiểm thử trên G++ 15.2.0 / MSYS2 UCRT64).

### 5.1. Clone mã nguồn từ GitHub

Mở **PowerShell** và chạy:

```powershell
git clone https://github.com/hunglan25/CalendarProject_prj1.git
cd CalendarProject_prj1
```

### 5.2. Biên dịch và chạy ứng dụng chính

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Iinclude main.cpp src/Date.cpp src/Calendar.cpp src/LinkedList.cpp src/EventManager.cpp src/FileManager.cpp src/UI.cpp -o calendar.exe
.\calendar.exe
```

### 5.3. Biên dịch và chạy toàn bộ 5 bộ Unit Test (152 test cases)

```powershell
# 1. Date Module (45 test cases)
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude test/test_date.cpp src/Date.cpp -o test_date.exe
.\test_date.exe

# 2. Calendar Module (33 test cases)
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude test/test_calendar.cpp src/Date.cpp src/Calendar.cpp -o test_calendar.exe
.\test_calendar.exe

# 3. LinkedList Module (36 test cases)
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude test/test_linked_list.cpp src/Date.cpp src/LinkedList.cpp -o test_linked_list.exe
.\test_linked_list.exe

# 4. EventManager Module (26 test cases)
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude test/test_event.cpp src/Date.cpp src/LinkedList.cpp src/EventManager.cpp -o test_event.exe
.\test_event.exe

# 5. FileManager Module (12 test cases)
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude test/test_file.cpp src/Date.cpp src/LinkedList.cpp src/FileManager.cpp -o test_file.exe
.\test_file.exe
```

---

## 6. Bảng phím tắt điều khiển & Định dạng file dữ liệu

### 6.1. Phím tắt điều khiển

| Phím | Chức năng |
|---|---|
| `A` hoặc `←` | Chuyển về tháng trước |
| `D` hoặc `→` | Chuyển sang tháng sau |
| `W` hoặc `↑` | Chuyển về năm trước |
| `S` hoặc `↓` | Chuyển sang năm sau |
| `G` | Nhảy tới một ngày cụ thể (`dd mm yyyy`) |
| `T` | Quay về ngày hiện hành (Today) |
| `N` | Thêm sự kiện mới (tự động lưu file) |
| `V` | Tra cứu sự kiện của một ngày trong phạm vi ±1 năm |
| `E` | Sửa giờ hoặc nội dung sự kiện (tự động sắp xếp & lưu file) |
| `R` | Xóa sự kiện thủ công (có xác nhận `Y/N`, tự động lưu file) |
| `Q` | Thoát chương trình và giải phóng bộ nhớ |

### 6.2. Định dạng file `data/events.txt`

Mỗi ngày có sự kiện được lưu thành một khối gồm: dòng ngày (`DD/MM/YYYY`), dòng số lượng sự kiện (`count`), và `count` dòng sự kiện (`HH:MM|Nội dung`):

```text
01/12/2026
3
08:00|Di hoc
14:30|Hop nhom
20:00|On bai
03/12/2026
2
07:00|Thi giua ky
15:00|Doc sach
```
