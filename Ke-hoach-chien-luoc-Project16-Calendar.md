# PHÂN TÍCH VÀ LẬP KẾ HOẠCH DỰ ÁN CALENDAR – PROJECT 16

**Tài liệu yêu cầu:** `Project16.docx` – Yêu cầu lập trình Project 1, Ứng dụng Calendar, GV Nguyễn Thị Thu Hương.

Dự án kết hợp kiến thức lập trình cơ bản, cấu trúc dữ liệu danh sách liên kết, thuật toán xử lý ngày tháng, quản lý bộ nhớ và thao tác với file.

Đề xuất triển khai bằng **C++**, sử dụng giao diện Console trong phiên bản đầu tiên. Chiến lược là chia dự án thành các module độc lập, hoàn thiện và kiểm thử từng module trước khi tích hợp thành ứng dụng hoàn chỉnh.

## Mục lục

1. [Phân tích yêu cầu dự án](#i-phân-tích-yêu-cầu-dự-án)
2. [Lựa chọn công nghệ](#ii-lựa-chọn-công-nghệ)
3. [Thiết kế kiến trúc hệ thống](#iii-thiết-kế-kiến-trúc-hệ-thống)
4. [Thiết kế cấu trúc dữ liệu](#iv-thiết-kế-cấu-trúc-dữ-liệu)
5. [Phân tích các thuật toán](#v-phân-tích-các-thuật-toán-cần-sử-dụng)
6. [Thiết kế lưu trữ dữ liệu](#vi-thiết-kế-lưu-trữ-dữ-liệu)
7. [Thiết kế giao diện](#vii-thiết-kế-giao-diện-người-dùng-wireframe)
8. [Tổ chức mã nguồn](#viii-tổ-chức-mã-nguồn-dự-án)
9. [Kế hoạch triển khai](#ix-kế-hoạch-triển-khai-dự-án)
10. [Phân chia công việc](#x-phân-chia-công-việc-nếu-làm-nhóm)
11. [Kế hoạch kiểm thử](#xi-kế-hoạch-kiểm-thử-testing)
12. [Phân tích rủi ro](#xii-phân-tích-rủi-ro)
13. [Chiến lược thực hiện tổng thể](#xiii-chiến-lược-thực-hiện-tổng-thể)

---

## I. Phân tích yêu cầu dự án

### 1. Các yêu cầu chức năng (Functional Requirements)

| Mã | Chức năng | Mô tả | Mức ưu tiên |
|---|---|---|---|
| F01 | Hiển thị lịch | Nhập tháng, năm và hiển thị lịch tương ứng | Bắt buộc |
| F02 | Điều hướng tháng | Chuyển sang tháng trước hoặc tháng sau bằng phím | Bắt buộc |
| F03 | Điều hướng năm | Chuyển sang năm trước hoặc năm sau bằng phím | Bắt buộc |
| F04 | Thêm sự kiện | Nhập ngày, giờ bắt đầu và nội dung ghi nhớ | Bắt buộc |
| F05 | Quản lý sự kiện | Lưu các sự kiện trong danh sách liên kết | Bắt buộc |
| F06 | Lưu dữ liệu | Ghi dữ liệu từ danh sách liên kết vào file | Bắt buộc |
| F07 | Đọc dữ liệu | Khôi phục các sự kiện từ file khi mở chương trình | Cần thiết |
| F08 | Hiển thị ghi nhớ | Mặc định hiển thị sự kiện của ngày hiện hành | Bắt buộc |
| F09 | Tra cứu sự kiện | Xem các sự kiện trong phạm vi thời gian được quy định | Bắt buộc |
| F10 | Xóa sự kiện quá hạn | Tự động xóa sự kiện cũ hơn thời hạn một năm | Bắt buộc |
| F11 | Giới hạn nhập sự kiện | Không cho phép nhập sự kiện trong tương lai quá ba năm | Bắt buộc |
| F12 | Sửa sự kiện | Thay đổi giờ hoặc nội dung sự kiện | Mở rộng |
| F13 | Xóa sự kiện thủ công | Xóa sự kiện do người dùng lựa chọn | Mở rộng |
| F14 | Sắp xếp sự kiện | Hiển thị sự kiện theo thứ tự thời gian | Mở rộng |

Các chức năng F01–F11 được xác định từ yêu cầu trong đề bài hoặc cần thiết để thực hiện yêu cầu đó. F12–F14 là những chức năng đề xuất bổ sung sau khi hoàn thành phần bắt buộc.

*Nguồn: Project16.docx, trang 1.*

### 2. Các quy tắc nghiệp vụ (Business Rules)

Đây là phần cần xác định rõ trước khi lập trình để tránh phải sửa lại cấu trúc chương trình về sau.

| Mã | Quy tắc nghiệp vụ |
|---|---|
| BR01 | Tháng phải nằm trong khoảng từ 1 đến 12 |
| BR02 | Ngày phải hợp lệ với tháng và năm tương ứng |
| BR03 | Phải xử lý chính xác năm nhuận |
| BR04 | Một ngày có thể chứa nhiều sự kiện |
| BR05 | Mỗi sự kiện chứa giờ bắt đầu và nội dung |
| BR06 | Giờ nằm trong khoảng 00:00 đến 23:59 |
| BR07 | Sự kiện của mỗi ngày được lưu bằng danh sách liên kết |
| BR08 | Sự kiện cũ hơn ngày hiện hành 365 ngày phải bị xóa |
| BR09 | Cho phép tra cứu sự kiện trong khoảng 365 ngày trước và sau ngày hiện hành |
| BR10 | Không cho phép tạo sự kiện sau ngày hiện hành quá 1095 ngày |
| BR11 | Dữ liệu không bị mất khi tắt chương trình |

### 3. Điểm chưa rõ trong đề bài

Đề bài quy định hai giới hạn khác nhau:

- Được xem lại sự kiện trong phạm vi trước và sau ngày hiện hành **1 năm**.
- Được nhập sự kiện trong tương lai không quá **3 năm**.

*Nguồn: Project16.docx, trang 1, đoạn cuối.*

```text
 Quá khứ                         Tương lai

         -365 ngày       Hôm nay       +365 ngày       +1095 ngày
─────────────┼──────────────┼──────────────┼────────────────┼──────────
 Phải xóa    │      Được phép tra cứu      │ Chỉ được tạo    │ Cấm tạo
             │                             │ và lưu sự kiện  │
```

Tạm thời, đề xuất tuân thủ cách hiểu này: sự kiện trong khoảng trên 1 đến 3 năm tới vẫn được lưu trữ nhưng chưa được tra cứu theo chức năng xem sự kiện thông thường.

Ngoài ra, đề bài chưa nói rõ có được thêm sự kiện vào ngày trong quá khứ hay không. Hai vấn đề này nên được xác nhận với giảng viên.

---

## II. Lựa chọn công nghệ

| Thành phần | Công nghệ đề xuất |
|---|---|
| Ngôn ngữ lập trình | C++17 |
| Môi trường lập trình | Visual Studio Code |
| Trình biên dịch | G++ |
| Giao diện | Console Application |
| Cấu trúc dữ liệu chính | Singly Linked List |
| Lưu trữ dữ liệu | Text File |
| Quản lý ngày hiện hành | Thư viện `<ctime>` |
| Đọc, ghi file | Thư viện `<fstream>` |
| Xử lý phím điều hướng | `<conio.h>` nếu chạy trên Windows |
| Quản lý mã nguồn | Git và GitHub |

**Chiến lược:** Không sử dụng cơ sở dữ liệu, framework đồ họa hay thư viện phức tạp ngay từ đầu. Trọng tâm của dự án là kỹ thuật lập trình và danh sách liên kết.

---

## III. Thiết kế kiến trúc hệ thống

Đề xuất chia chương trình thành **6 module chính**.

```text
                     CALENDAR APPLICATION
                              │
                       Main Controller
                              │
       ┌───────────┬──────────┼──────────┬────────────┐
       │           │          │          │            │
      Date      Calendar    Event       File         UI
     Module      Module    Manager     Manager      Module
       │                      │
       │                 Linked List
       │                      │
  Xử lý ngày             Quản lý các
  tháng, năm                sự kiện
```

| Module | Trách nhiệm |
|---|---|
| Date Module | Xử lý ngày tháng, năm nhuận, khoảng cách giữa hai ngày |
| Calendar Module | Tính toán và hiển thị lịch theo tháng |
| Linked List Module | Quản lý các nút ngày và sự kiện |
| Event Manager | Thêm, tìm kiếm, xóa và kiểm tra giới hạn sự kiện |
| File Manager | Đọc và ghi dữ liệu |
| UI & Main Controller | Giao diện, xử lý phím và điều phối hoạt động |

Việc chia module giúp dễ phân công công việc, kiểm thử độc lập và hạn chế tình trạng sửa một chức năng làm ảnh hưởng đến toàn bộ chương trình.

---

## IV. Thiết kế cấu trúc dữ liệu

Đây là **phần quan trọng nhất của dự án**.

Đề bài yêu cầu thông tin ghi nhớ của một ngày phải được lưu trong một danh sách liên kết, nút đầu chứa ngày và các nút sau chứa những sự kiện cần ghi nhớ.

*Nguồn: Project16.docx, trang 1, đoạn mô tả chức năng ghi nhớ.*

### 1. Cấu trúc Date

```cpp
struct Date {
    int day;
    int month;
    int year;
};
```

Dùng để lưu trữ ngày tháng và phục vụ các phép so sánh.

### 2. Cấu trúc Time

```cpp
struct Time {
    int hour;
    int minute;
};
```

Dùng để lưu giờ bắt đầu của một sự kiện.

### 3. Cấu trúc EventNode

```cpp
struct EventNode {
    Time startTime;
    string content;
    EventNode* next;
};
```

Mỗi nút chứa thông tin của một sự kiện và con trỏ trỏ đến sự kiện tiếp theo.

### 4. Cấu trúc DayNode

```cpp
struct DayNode {
    Date date;
    EventNode* firstEvent;
    DayNode* nextDay;
};
```

| Thuộc tính | Ý nghĩa |
|---|---|
| `date` | Ngày chứa các sự kiện |
| `firstEvent` | Con trỏ đến sự kiện đầu tiên của ngày |
| `nextDay` | Con trỏ đến ngày có sự kiện tiếp theo |

### 5. Mô hình danh sách liên kết tổng thể

Giả sử chương trình có dữ liệu của ba ngày khác nhau:

```text
head
 │
 ▼
[01/12/2026] ──────► [03/12/2026] ──────► [05/12/2026] ──► NULL
 │                    │                    │
 ▼                    ▼                    ▼
[08:00 - Đi học]    [07:00 - Thi]       [09:00 - Họp nhóm]
 │                    │                    │
 ▼                    ▼                    ▼
[14:00 - Họp nhóm]  [15:00 - Đọc sách]    NULL
 │                    │
 ▼                    ▼
[20:00 - Ôn bài]     NULL
 │
 ▼
NULL
```

Đây là mô hình **danh sách liên kết hai tầng**.

Tầng thứ nhất quản lý các ngày có sự kiện. Tầng thứ hai quản lý các sự kiện thuộc từng ngày. `DayNode` đóng vai trò nút đầu chứa ngày, còn `EventNode` là các nút sự kiện nối tiếp.

**Ưu điểm:**

- Đáp ứng mô hình danh sách liên kết theo ngày của đề bài.
- Không cần cấp phát bộ nhớ cho những ngày không có sự kiện.
- Dễ dàng thêm, sửa và xóa sự kiện.
- Dễ dàng xóa toàn bộ sự kiện của một ngày quá hạn.
- Thuận tiện khi đọc và ghi file.
- Vận dụng được kiến thức con trỏ và cấp phát bộ nhớ động.

---

## V. Phân tích các thuật toán cần sử dụng

### 1. Thuật toán xử lý ngày tháng

Module này cần xây dựng các hàm:

```cpp
bool isLeapYear(int year);
int daysInMonth(int month, int year);
bool isValidDate(Date date);
Date getCurrentDate();
long long dateToDays(Date date);
long long daysBetween(Date a, Date b);
int getDayOfWeek(Date date);
Date nextDay(Date date);
Date previousDay(Date date);
```

**Kiểm tra năm nhuận:**

```cpp
bool isLeapYear(int year) {
    return (year % 400 == 0) ||
           (year % 4 == 0 && year % 100 != 0);
}
```

**Chuyển đổi ngày thành số ngày:**

Hàm `dateToDays()` sẽ chuyển một ngày thành số ngày tính từ một mốc cố định.

Khi đó, việc tính khoảng cách giữa hai ngày trở nên đơn giản:

```cpp
long long daysBetween(Date a, Date b) {
    return dateToDays(b) - dateToDays(a);
}
```

Đây là hàm đặc biệt quan trọng vì có thể sử dụng để so sánh ngày tháng, tính thứ trong tuần, kiểm tra sự kiện quá hạn và kiểm tra giới hạn ba năm.

**Nên hoàn thiện Date Module đầu tiên**, bởi hầu hết các chức năng còn lại đều phụ thuộc vào module này.

### 2. Thuật toán hiển thị lịch

Hình minh họa ở trang 1 của đề bài sử dụng lịch dạng bảng gồm bảy cột tương ứng với bảy ngày trong tuần, bắt đầu từ Chủ nhật.

Ví dụ giao diện:

```text
===================================
          DECEMBER 2026
===================================
 Sun Mon Tue Wed Thu Fri Sat
           1   2   3   4   5
   6   7   8   9  10  11  12
  13  14  15  16  17  18  19
  20  21  22  23  24  25  26
  27  28  29  30  31
===================================
```

Quy trình thuật toán:

1. Xác định số ngày của tháng.
2. Xác định ngày đầu tiên của tháng là thứ mấy.
3. In các ô trống trước ngày đầu tiên.
4. Lần lượt in các ngày trong tháng.
5. Xuống dòng khi kết thúc một tuần.

Có thể mở rộng bằng cách đánh dấu ngày hiện hành, ngày được lựa chọn và các ngày có sự kiện.

### 3. Thuật toán thêm sự kiện

```text
              Nhập thông tin sự kiện
                        │
                        ▼
                Kiểm tra hợp lệ
                   /         \
                Sai           Đúng
                 │              │
           Báo lỗi              ▼
                        Kiểm tra giới hạn
                            thời gian
                           /         \
                         Sai         Đúng
                          │            │
                       Báo lỗi         ▼
                                Tìm DayNode
                                 /        \
                            Không có      Đã có
                                │            │
                          Tạo DayNode        │
                                └──────┬─────┘
                                       ▼
                                Tạo EventNode
                                       │
                                       ▼
                               Chèn vào danh sách
                                       │
                                       ▼
                                   Ghi file
```

Đề xuất chèn sự kiện theo thứ tự tăng dần của giờ bắt đầu thay vì luôn thêm vào cuối danh sách.

```text
Trước khi thêm:

08:00 → 15:00 → 20:00 → NULL

Thêm sự kiện lúc 10:00:

08:00 → 10:00 → 15:00 → 20:00 → NULL
```

Như vậy, chương trình không cần sắp xếp lại mỗi lần hiển thị.

### 4. Thuật toán tự động xóa sự kiện quá hạn

```cpp
long long diff = daysBetween(today, eventDate);

if (diff < -365) {
    // Xóa toàn bộ sự kiện của ngày này
}
```

Nên thực hiện việc kiểm tra quá hạn khi:

- Khởi động chương trình.
- Ngày hiện hành thay đổi trong lúc chương trình đang chạy.
- Trước khi ghi dữ liệu xuống file.

Nếu các `DayNode` được sắp xếp tăng dần theo ngày, chương trình chỉ cần duyệt và xóa các nút quá hạn từ đầu danh sách cho đến khi gặp ngày còn hợp lệ.

Sau khi xóa, phải sử dụng `delete` để giải phóng bộ nhớ và cập nhật lại file.

### 5. Thuật toán kiểm tra giới hạn tạo sự kiện

```cpp
long long diff = daysBetween(today, eventDate);

if (diff > 1095) {
    cout << "Khong the tao su kien sau 3 nam";
    return;
}
```

Tương tự, kiểm tra phạm vi tra cứu:

```cpp
if (diff >= -365 && diff <= 365) {
    // Cho phép xem sự kiện
}
```

Sử dụng quy ước một năm bằng 365 ngày để đơn giản hóa quá trình triển khai, phù hợp với cách quy đổi mà đề bài cho phép.

---

## VI. Thiết kế lưu trữ dữ liệu

### 1. Cấu trúc file

Tên file đề xuất: `events.txt`.

Nội dung:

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
05/12/2026
1
09:00|Hop nhom
```

Mỗi khối dữ liệu gồm ngày, số lượng sự kiện và thông tin của từng sự kiện.

### 2. Các hàm xử lý file

```cpp
void saveToFile(DayNode* head);
void loadFromFile(DayNode*& head);
```

Quy trình lưu trữ:

```text
Khởi động chương trình
           │
           ▼
     Đọc events.txt
           │
           ▼
 Khôi phục danh sách liên kết
           │
           ▼
    Xóa sự kiện quá hạn
           │
           ▼
    Người dùng thao tác
           │
           ▼
  Cập nhật danh sách liên kết
           │
           ▼
      Ghi events.txt
```

Nên lưu file ngay sau mỗi thao tác thay đổi dữ liệu để giảm nguy cơ mất thông tin khi chương trình bị đóng đột ngột. Khi hoàn thiện, có thể ghi vào file tạm trước rồi thay thế file chính sau khi ghi thành công.

---

## VII. Thiết kế giao diện người dùng (Wireframe)

Đề xuất giao diện Console như sau:

```text
==================================================
                 CALENDAR APPLICATION
==================================================
                    DECEMBER 2026

       SUN  MON  TUE  WED  THU  FRI  SAT

                 [1]   2    3*   4    5*
         6    7    8   9   10   11   12
        13   14   15  16   17   18   19
        20   21   22  23   24   25   26
        27   28   29  30   31

--------------------------------------------------
 Selected date: 01/12/2026

 EVENTS:

 1. 08:00 - Di hoc
 2. 14:00 - Hop nhom
 3. 20:00 - On bai

--------------------------------------------------
 [A] Previous Month     [D] Next Month
 [W] Previous Year      [S] Next Year
 [G] Go to Date         [T] Today
 [N] Add Event          [V] View Events
 [E] Edit Event         [R] Remove Event
 [Q] Exit
==================================================
```

Trong đó, `[1]` là ngày được chọn, dấu `*` đánh dấu ngày có sự kiện. Khi mới khởi động, ngày được chọn mặc định là ngày hiện hành.

Giao diện này là phương án đề xuất, không phải yêu cầu bắt buộc phải sử dụng chính xác các phím như trên.

---

## VIII. Tổ chức mã nguồn dự án

Không nên viết toàn bộ chương trình trong một file `main.cpp`.

Đề xuất cấu trúc thư mục:

```text
CalendarProject/
│
├── main.cpp
│
├── include/
│   ├── Date.h
│   ├── Calendar.h
│   ├── LinkedList.h
│   ├── EventManager.h
│   ├── FileManager.h
│   └── UI.h
│
├── src/
│   ├── Date.cpp
│   ├── Calendar.cpp
│   ├── LinkedList.cpp
│   ├── EventManager.cpp
│   ├── FileManager.cpp
│   └── UI.cpp
│
├── data/
│   └── events.txt
│
├── tests/
│   ├── test_date.cpp
│   ├── test_calendar.cpp
│   └── test_event.cpp
│
├── docs/
│   ├── requirements.md
│   ├── design.md
│   └── test_cases.md
│
├── .gitignore
└── README.md
```

### Danh sách các hàm cần triển khai

| Module | Hàm chính |
|---|---|
| Date | `isLeapYear()` |
| Date | `daysInMonth()` |
| Date | `isValidDate()` |
| Date | `dateToDays()` |
| Date | `daysBetween()` |
| Date | `getDayOfWeek()` |
| Date | `getCurrentDate()` |
| Calendar | `displayCalendar()` |
| Calendar | `nextMonth()` |
| Calendar | `previousMonth()` |
| Calendar | `nextYear()` |
| Calendar | `previousYear()` |
| Linked List | `createDayNode()` |
| Linked List | `createEventNode()` |
| Linked List | `findDay()` |
| Linked List | `insertDay()` |
| Linked List | `insertEvent()` |
| Linked List | `deleteEvent()` |
| Linked List | `deleteDay()` |
| Linked List | `clearList()` |
| Event Manager | `addEvent()` |
| Event Manager | `showEvents()` |
| Event Manager | `removeExpiredEvents()` |
| Event Manager | `editEvent()` |
| File Manager | `loadFromFile()` |
| File Manager | `saveToFile()` |
| UI | `displayMenu()` |
| UI | `handleInput()` |

---

## IX. Kế hoạch triển khai dự án

Đề xuất chia dự án thành **4 Sprint trong 14 ngày**. Đây là tiến độ tham khảo vì chưa có thông tin về thời hạn nộp bài và số lượng thành viên.

### Sprint 1 – Xây dựng nền tảng (Ngày 1–3)

**Mục tiêu:** Hoàn thành hệ thống xử lý ngày tháng và hiển thị lịch.

| Công việc | Thời gian |
|---|---|
| Phân tích yêu cầu | Ngày 1 |
| Thiết kế cấu trúc dữ liệu | Ngày 1 |
| Khởi tạo GitHub Repository | Ngày 1 |
| Xây dựng Date Module | Ngày 2 |
| Xây dựng Calendar Module | Ngày 3 |
| Kiểm thử năm nhuận và hiển thị lịch | Ngày 3 |

**Kết quả:** Chương trình có thể nhập tháng, năm và hiển thị lịch chính xác.

### Sprint 2 – Quản lý sự kiện (Ngày 4–7)

**Mục tiêu:** Hoàn thiện danh sách liên kết.

| Công việc | Thời gian |
|---|---|
| Xây dựng `DayNode`, `EventNode` | Ngày 4 |
| Thêm và tìm kiếm ngày | Ngày 4 |
| Thêm sự kiện theo giờ | Ngày 5 |
| Hiển thị danh sách sự kiện | Ngày 6 |
| Kiểm tra giới hạn thời gian | Ngày 6 |
| Xóa sự kiện quá hạn | Ngày 7 |
| Kiểm tra quản lý bộ nhớ | Ngày 7 |

**Kết quả:** Chương trình có thể quản lý sự kiện trong bộ nhớ RAM.

### Sprint 3 – Lưu trữ và tích hợp (Ngày 8–10)

**Mục tiêu:** Hoàn thiện các chức năng bắt buộc.

| Công việc | Thời gian |
|---|---|
| Thiết kế cấu trúc file | Ngày 8 |
| Xây dựng hàm đọc và ghi file | Ngày 8 |
| Xây dựng giao diện Console | Ngày 9 |
| Điều hướng bằng bàn phím | Ngày 9 |
| Tích hợp các module | Ngày 10 |
| Kiểm thử luồng hoạt động | Ngày 10 |

**Kết quả:** Sản phẩm khả dụng tối thiểu (MVP) đáp ứng các yêu cầu bắt buộc của đề bài.

### Sprint 4 – Hoàn thiện sản phẩm (Ngày 11–14)

**Mục tiêu:** Nâng cao chất lượng và chuẩn bị bảo vệ dự án.

| Công việc | Thời gian |
|---|---|
| Bổ sung sửa và xóa sự kiện | Ngày 11 |
| Cải thiện giao diện, màu sắc | Ngày 12 |
| Kiểm thử toàn bộ hệ thống | Ngày 12–13 |
| Sửa lỗi, tối ưu mã nguồn | Ngày 13 |
| Viết README và báo cáo | Ngày 14 |
| Chuẩn bị demo sản phẩm | Ngày 14 |

### Biểu đồ Gantt tổng quan

```text
Công việc                Ngày triển khai
                         12345678901234
───────────────────────────────────────
Phân tích yêu cầu        █
Thiết kế hệ thống        █
Date Module               █
Calendar Module            █
Linked List                 ██
Event Manager                ███
File Manager                    █
Giao diện Console                █
Tích hợp hệ thống                 █
Chức năng mở rộng                  ██
Kiểm thử toàn bộ                    ██
Báo cáo và Demo                       █
```

---

## X. Phân chia công việc nếu làm nhóm

Giả sử nhóm có 4 thành viên:

| Thành viên | Nhiệm vụ chính | Khối lượng dự kiến |
|---|---|---:|
| Thành viên 1 | Date Module, Calendar Module | 25% |
| Thành viên 2 | Linked List Module, Event Manager | 30% |
| Thành viên 3 | File Manager, kiểm thử dữ liệu | 20% |
| Thành viên 4 | Giao diện, tích hợp hệ thống | 25% |

Các thành viên nên thống nhất trước cấu trúc `Date`, `Time`, `EventNode`, `DayNode` và khai báo các hàm trong file `.h` để có thể lập trình song song.

### Chiến lược quản lý GitHub

```text
main
  │
  └── develop
        ├── feature/date-calendar
        ├── feature/linked-list
        ├── feature/event-manager
        ├── feature/file-manager
        └── feature/ui
```

Nhánh `main` chỉ chứa phiên bản ổn định. Các chức năng được phát triển trên nhánh `feature`, sau khi kiểm thử sẽ được hợp nhất vào `develop`.

---

## XI. Kế hoạch kiểm thử (Testing)

| Test case | Dữ liệu kiểm thử | Kết quả mong đợi |
|---|---|---|
| TC01 | Tháng 2/2024 | Hiển thị 29 ngày |
| TC02 | Tháng 2/2025 | Hiển thị 28 ngày |
| TC03 | Tháng 2/1900 | Hiển thị 28 ngày |
| TC04 | Tháng 2/2000 | Hiển thị 29 ngày |
| TC05 | Tháng 13 | Báo lỗi |
| TC06 | Ngày 31/04/2026 | Báo lỗi |
| TC07 | Chuyển tiếp tháng 12/2026 | Tháng 1/2027 |
| TC08 | Chuyển lùi tháng 1/2027 | Tháng 12/2026 |
| TC09 | Nhập giờ 25:00 | Báo lỗi |
| TC10 | Thêm nhiều sự kiện cùng ngày | Lưu đầy đủ |
| TC11 | Thêm sự kiện trùng giờ | Cho phép lưu cả hai sự kiện theo phương án đề xuất |
| TC12 | Tạo sự kiện sau 1095 ngày | Cho phép |
| TC13 | Tạo sự kiện sau 1096 ngày | Từ chối |
| TC14 | Sự kiện cũ đúng 365 ngày | Không bị xóa |
| TC15 | Sự kiện cũ 366 ngày | Tự động xóa |
| TC16 | Tra cứu sự kiện sau 365 ngày | Cho phép |
| TC17 | Tra cứu sự kiện sau 366 ngày | Từ chối theo phương án đang chọn |
| TC18 | Tắt và mở lại chương trình | Dữ liệu không bị mất |
| TC19 | File dữ liệu không tồn tại | Khởi tạo danh sách rỗng |
| TC20 | Xóa toàn bộ danh sách | Không bị lỗi con trỏ |
| TC21 | Ngày không có sự kiện | Hiển thị thông báo phù hợp |
| TC22 | File dữ liệu bị sai định dạng | Thông báo lỗi, không ghi đè dữ liệu lỗi một cách tự động |

---

## XII. Phân tích rủi ro

| Rủi ro | Mức độ | Phương án xử lý |
|---|---|---|
| Tính sai ngày trong tuần | Cao | Kiểm thử Date Module độc lập |
| Xử lý sai năm nhuận | Cao | Kiểm thử các năm 1900, 2000, 2024 |
| Lỗi con trỏ danh sách liên kết | Cao | Kiểm tra `nullptr` trước khi truy cập |
| Rò rỉ bộ nhớ | Cao | Giải phóng từng nút bằng `delete` |
| Mất dữ liệu trong file | Cao | Sử dụng file tạm và kiểm tra kết quả ghi |
| Hiểu sai giới hạn 1 năm và 3 năm | Cao | Xác nhận lại với giảng viên |
| Xung đột mã nguồn khi làm nhóm | Trung bình | Chia module và nhánh Git riêng |
| Dành quá nhiều thời gian cho giao diện | Trung bình | Hoàn thành MVP trước |
| Chậm tiến độ | Trung bình | Ưu tiên chức năng bắt buộc |

---

## XIII. Chiến lược thực hiện tổng thể

Thứ tự phát triển đề xuất của dự án:

```text
     1. Xử lý ngày tháng
              ↓
     2. Hiển thị lịch
              ↓
     3. Xây dựng danh sách liên kết
              ↓
     4. Quản lý sự kiện
              ↓
     5. Kiểm tra các giới hạn thời gian
              ↓
     6. Đọc và ghi file
              ↓
     7. Xây dựng giao diện
              ↓
     8. Tích hợp hệ thống
              ↓
     9. Kiểm thử và hoàn thiện
```

Không nên bắt đầu bằng việc thiết kế giao diện đẹp hay viết toàn bộ chương trình trong `main.cpp`.

**Ba trụ cột kỹ thuật của dự án** cần tập trung nhất là:

| Trụ cột | Kiến thức vận dụng |
|---|---|
| Date Processing | Thuật toán, toán học, xử lý ngày tháng |
| Linked List | Struct, con trỏ, cấp phát động, quản lý bộ nhớ |
| File Processing | Đọc, ghi file và lưu trữ dữ liệu lâu dài |

Khi ba thành phần này hoạt động chính xác, phần giao diện và tích hợp chương trình sẽ đơn giản hơn rất nhiều.

**Công việc đầu tiên nên thực hiện ngay là xây dựng Date Module**, bao gồm các hàm kiểm tra năm nhuận, tính số ngày trong tháng, xác định thứ trong tuần và tính khoảng cách giữa hai ngày. Đây sẽ là nền tảng cho toàn bộ dự án Calendar.
