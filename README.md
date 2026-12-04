# Hệ thống đèn giao thông 2 tuyến đường (CO3009 - STM32F103RB)

Bài tập lớn môn **Vi Xử Lý – Vi Điều Khiển (CO3009)** — Trường Đại học Bách Khoa, ĐHQG-HCM.

- **Sinh viên thực hiện**: Nguyễn Quang Hùng (MSSV: `2311297` – Lớp: `L01` – Nhóm: `297`)
- **Vi điều khiển / Board**: `XNUCLEO-F103RB` (`STM32F103RBTx`, `64 MHz` HSI+PLL, tick `TIM2 = 10 ms`)
- **Repository**: https://github.com/qhung2405/BTLCO3009

---

## 1. Tính năng chính

- **Scheduler $O(1)$**: Hiện thực theo mô hình Delta Queue tĩnh (`SCH_MAX_TASKS = 40`), `SCH_Update()` đạt $O(1)$ trong ngắt `TIM2` 10 ms, hỗ trợ periodic task và one-shot task (`Period = 0`).
- **Chế độ Tự động (`MODE_AUTO`)**: Điều khiển 2 tuyến đèn giao thông luân phiên (`Xanh -> Vàng -> Đỏ`), mặc định `Đỏ = 8s`, `Vàng = 3s`, `Xanh = 5s`, hiển thị đếm ngược cùng nhiệt độ/độ ẩm trên LCD 16x2.
- **Chế độ Bằng tay (`MODE_MANUAL`)**: Chuyển pha đèn tiến/lùi bằng nút nhấn và hỗ trợ reset về trạng thái mặc định kèm pha Vàng an toàn 1,5 giây khi tuyến 2 đang Xanh.
- **Chế độ Chỉnh thời gian (`MODE_TUNING`)**: Chỉnh thời gian từng màu Đỏ / Vàng / Xanh (`1–99s`), hỗ trợ nhấn giữ để tăng/giảm nhanh, nhấn đồng thời `BTN_2 + BTN_3` để đặt lại `1s`, và kiểm tra ràng buộc `R == Y + G` trước khi lưu.
- **Cảm biến môi trường DHT20 & LCD I2C**: Đọc cảm biến `DHT20` (`0x38`) theo cơ chế non-blocking chu kỳ 500 ms trên `I2C1` và hiển thị lên LCD 16x2 PCF8574 (`0x27` / `0x3F`).
- **Tách lớp phần cứng / máy trạng thái**: Các file `global.c` và `fsm_*.c` không gọi trực tiếp hàm `HAL_*`.

---

## 2. Cấu trúc thư mục

```text
BTLCO3009/
├── Core/
│   ├── Inc/
│   │   ├── global.h          # Biến dùng chung và hàm điều phối FSM
│   │   ├── scheduler.h       # Scheduler O(1) dạng Delta Queue
│   │   ├── software_timer.h  # Software timer độ phân giải 10 ms
│   │   ├── button.h          # Đọc và chống dội 4 nút nhấn (active-low)
│   │   ├── traffic_light.h   # Điều khiển đèn giao thông 2-bit Grove
│   │   ├── dht20.h           # Driver cảm biến nhiệt độ/độ ẩm DHT20 (I2C1)
│   │   ├── lcd.h             # Driver LCD 16x2 I2C (PCF8574)
│   │   ├── fsm_automatic.h   # Máy trạng thái chế độ Tự động & Init
│   │   ├── fsm_manual.h      # Máy trạng thái chế độ Bằng tay
│   │   ├── fsm_tuning.h      # Máy trạng thái chế độ Chỉnh thời gian
│   │   └── main.h
│   └── Src/
│       ├── global.c
│       ├── scheduler.c
│       ├── software_timer.c
│       ├── button.c
│       ├── traffic_light.c
│       ├── dht20.c
│       ├── lcd.c
│       ├── fsm_automatic.c
│       ├── fsm_manual.c
│       ├── fsm_tuning.c
│       └── main.c
├── Drivers/                  # STM32F1xx HAL Driver & CMSIS
├── BTL.ioc                   # Cấu hình STM32CubeMX
└── STM32F103RBTX_FLASH.ld    # Linker script cho STM32F103RBTx
```

---

## 3. Hướng dẫn build và nạp chương trình

1. **Clone mã nguồn**:
   ```bash
   git clone https://github.com/qhung2405/BTLCO3009
   ```
2. **Mở dự án trong STM32CubeIDE**:
   - Chọn **File → Open Projects from File System...** và trỏ tới thư mục dự án.
3. **Kiểm tra cấu hình trong `BTL.ioc`**:
   - Board: `NUCLEO-F103RB`
   - `SYS → Debug`: `Serial Wire`
   - `TIM2`: `Prescaler = 63999`, `Period = 9` (tạo ngắt 10 ms ở xung nhịp `64 MHz`)
   - `I2C1`: `100 kHz` (dùng chung cho LCD PCF8574 và DHT20)
4. **Build và nạp**:
   - Build dự án (`Ctrl + B`).
   - Nhấn **Run** (`F11` hoặc `Ctrl + F11`) để nạp xuống mạch `XNUCLEO-F103RB`.

---

## 4. Hướng dẫn vận hành

Sau khi cấp nguồn hoặc reset, mạch giữ cả 2 tuyến đèn Đỏ trong `1,5s` và hiển thị màn hình chào trước khi vào chế độ **Tự động** (`L1: Xanh 5s` – `L2: Đỏ 8s`).

| Nút nhấn | Chân MCU | Chế độ Tự động (`AUTO`) | Chế độ Bằng tay (`MANUAL`) | Chế độ Chỉnh thời gian (`CONFIG`) |
|---|---|---|---|---|
| `BTN_1` | `PA8` | Chuyển sang `MANUAL` | Chuyển sang `CONFIG` | Hủy thay đổi, quay về `AUTO` |
| `BTN_2` | `PA9` | — | Chuyển pha đèn kế tiếp | Tăng giá trị (`1–99s`, hỗ trợ nhấn giữ) |
| `BTN_3` | `PC7` | — | Chuyển pha đèn trước đó | Giảm giá trị (`1–99s`, hỗ trợ nhấn giữ) |
| `BTN_4` | `PB6` | Đổi màn hình đếm ngược / chi tiết DHT20 | Reset về `L1:GRN / L2:RED` (qua pha Vàng 1,5s nếu `L2` đang Xanh) | Chuyển màu (`RED → YELLOW → GREEN`), ở `GREEN` kiểm tra `R == Y + G` và lưu |

- **Phím tắt trong `CONFIG`**: Nhấn đồng thời `BTN_2 + BTN_3` để đặt giá trị đang chỉnh về `1s`.
- Nếu `R != Y + G` khi lưu ở `CONFIG`, LCD hiển thị `CONFIG ERR / R != Y + G` trong `1,5s` rồi khôi phục giá trị cũ và quay về `CONFIG RED`.
