# 📚 Smart Library System - IoT-Based Book Management

[![English](https://img.shields.io/badge/Language-English-blue)](#-english-version) [![Tiếng Việt](https://img.shields.io/badge/Ngôn_ngữ-Tiếng_Việt-red)](#-bản-tiếng-việt)

---

## 🇬🇧 English Version

A distributed IoT library management system that automates book locating and inventory tracking. The project integrates a web-based administration dashboard with hardware-level visual and audio cues.

### 🚀 Key Technical Features
* **Persistent Data Storage:** Utilizes **LittleFS** on ESP8266 to store and manage `book_stock.json`. [cite_start]This ensures data persistence across reboots, allowing for real-time inventory updates[cite: 298, 301].
* **Dynamic Web HMI:** A comprehensive dashboard (HTML/CSS/JS) allows users to search for books and Admins to manage stock. It uses **Fetch API** for seamless synchronization with the ESP8266 backend.
* [cite_start]**Distributed Control Logic:** * **ESP8266 (Gateway):** Handles WiFi AP, Web Server, and JSON data parsing[cite: 298, 301].
    * [cite_start]**Arduino (Node):** Receives target coordinates `(Row, Col)` via UART and triggers the corresponding hardware response[cite: 265, 289, 290].
* **Interactive Feedback:** * **Visual:** Controls a 4x2 LED Matrix to pinpoint the book's physical location.
    * **Audio:** Integrates **DFPlayer Mini** to provide voice instructions (e.g., "Please borrow the book at Row X, Column Y").

### 📐 System Architecture


---

## 🇻🇳 Bản Tiếng Việt

Hệ thống quản lý thư viện thông minh IoT giúp tự động hóa việc tìm kiếm vị trí sách và quản lý kho. Dự án kết hợp giữa giao diện quản trị dựa trên Web và các tín hiệu phản hồi trực quan bằng âm thanh/ánh sáng tại tủ sách thực tế.

### 🚀 Tính năng kỹ thuật nổi bật
* **Lưu trữ dữ liệu bền vững:** Ứng dụng **LittleFS** trên ESP8266 để quản lý tệp `book_stock.json`. [cite_start]Điều này cho phép hệ thống lưu giữ số lượng và vị trí sách ngay cả khi mất điện[cite: 298, 301].
* **Giao diện quản lý Web:** Dashboard (tích hợp trong `web_full.h`) cho phép người mượn tìm kiếm sách và Admin quản lý kho (thêm/xóa/sửa). Giao diện giao tiếp với vi điều khiển qua các Endpoint JSON.
* [cite_start]**Phân tầng xử lý (Distributed Processing):** * **ESP8266:** Đóng vai trò bộ não trung tâm, xử lý các request từ người dùng và quản lý cơ sở dữ liệu sách[cite: 298, 301].
    * [cite_start]**Arduino:** Đóng vai trò khối chấp hành, nhận tọa độ từ ESP8266 qua Serial để điều khiển đèn và loa[cite: 265, 289, 290].
* **Tương tác đa phương tiện:**
    * **Ánh sáng:** Điều khiển ma trận LED 4 hàng x 2 cột để chỉ chính xác vị trí ngăn tủ cần tìm.
    * **Âm thanh:** Sử dụng **DFPlayer Mini** để phát giọng nói hướng dẫn người dùng mượn/trả sách thời gian thực.

### ⚙️ Hướng dẫn cài đặt
1.  **Nạp Code ESP8266:** Nạp `esp01_SmartLibrary.ino`. Đảm bảo đã cài plugin LittleFS để upload file dữ liệu sách.
2.  **Nạp Code Arduino:** Nạp `arduino_SmartLibrary.ino`. Kết nối chân Tx của ESP vào Rx của Arduino.
3.  **Sử dụng:** Kết nối WiFi `SmartLibrary_ESP`, truy cập địa chỉ IP của module và bắt đầu trải nghiệm mượn sách.
