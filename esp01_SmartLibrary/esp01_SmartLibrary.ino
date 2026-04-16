#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ArduinoJson.h>
#include <LittleFS.h> // --- BỔ SUNG THƯ VIỆN LƯU TRỮ ---

#include "web_full.h"

// ----------------------------------------------------------------------
// 1. CẤU HÌNH CHUNG
// ----------------------------------------------------------------------
const char* ap_ssid = "SmartLibrary_ESP";
const char* ap_password = "JasonNguyen";
const char* adminLibraryPassword = "admin123";

ESP8266WebServer server(80);

const size_t JSON_DOC_SIZE = 2048;
StaticJsonDocument<JSON_DOC_SIZE> bookStockJson; 
StaticJsonDocument<JSON_DOC_SIZE> bookDataDoc;

const char* dataFile = "/book_stock.json"; // --- BỔ SUNG: Tên file lưu trữ ---

// --- START: BỔ SUNG CÁC HÀM LƯU/TẢI DỮ LIỆU ---

// Hàm lưu trữ dữ liệu bookStockJson vào file trên LittleFS
void saveBookStock() {
  File file = LittleFS.open(dataFile, "w"); // Mở file ở chế độ ghi ("w")
  if (!file) {
    Serial.println("Failed to open file for writing");
    return;
  }

  if (serializeJson(bookStockJson, file) == 0) {
    Serial.println("Failed to write to file");
  } else {
    Serial.println("Book stock saved to LittleFS successfully.");
  }
  
  file.close();
}

// Hàm tải dữ liệu từ file trên LittleFS vào biến bookStockJson
void loadBookStock() {
  if (LittleFS.exists(dataFile)) {
    File file = LittleFS.open(dataFile, "r"); // Mở file ở chế độ đọc ("r")
    if (!file) {
      Serial.println("Failed to open file for reading");
      return;
    }

    DeserializationError error = deserializeJson(bookStockJson, file);
    if (error) {
      Serial.println("Failed to parse JSON file, using empty stock.");
      bookStockJson.to<JsonObject>(); // Nếu file lỗi, tạo object rỗng
    } else {
      Serial.println("Book stock loaded from LittleFS successfully.");
    }

    file.close();
  } else {
    Serial.println("Data file not found. Initializing empty book stock.");
    bookStockJson.to<JsonObject>(); // Nếu file không tồn tại, tạo object rỗng
  }
}

// --- END: BỔ SUNG CÁC HÀM LƯU/TẢI DỮ LIỆU ---


// ----------------------------------------------------------------------
// 2. XỬ LÝ TRANG CHỦ & LẤY DỮ LIỆU (KHÔNG ĐỔI)
// ----------------------------------------------------------------------
void handleRoot() {
    String htmlContent;
    htmlContent.reserve(12000);
    htmlContent = FPSTR(HTML_PAGE);
    server.send(200, "text/html", htmlContent);
}

void handleGetBooks() {
    String jsonOutput;
    serializeJson(bookStockJson, jsonOutput);
    server.send(200, "application/json", jsonOutput);
    Serial.println("Sent current book stock to a new client.");
}

// ----------------------------------------------------------------------
// 3. XỬ LÝ API ĐỒNG BỘ DỮ LIỆU (CÓ CHỈNH SỬA)
// ----------------------------------------------------------------------
// void handleDataSync() {
//     if (server.method() != HTTP_POST) {
//         server.send(405, "text/plain", "Method Not Allowed");
//         return;
//     }

//     String body = server.arg("plain");
//     DeserializationError error = deserializeJson(bookDataDoc, body);
//     if (error) {
//         Serial.print("JSON Parse Error: ");
//         Serial.println(error.f_str());
//         server.send(400, "text/plain", "Invalid JSON");
//         return;
//     }

//     bookStockJson.clear(); 
//     bookStockJson = bookDataDoc["book_stock"].as<JsonObject>(); 
    
//     // --- BỔ SUNG: LƯU LẠI DỮ LIỆU SAU KHI CẬP NHẬT ---
//     saveBookStock();
//     // ----------------------------------------------------

//     Serial.println("--- Book Stock Updated on ESP ---");
//     serializeJsonPretty(bookStockJson, Serial);
//     Serial.println("\n---------------------------------");
    
//     const char* action = bookDataDoc["action"];
//     Serial.print("Action from client: ");
//     Serial.println(action);

//     if (strcmp(action, "Confirmed Borrow") == 0) {
//         const char* location = bookDataDoc["borrow_location"];
//         Serial.printf("Confirmed Borrow at location: %s\n", location);
//         if (location != nullptr) {
//             int row, col;
//             if (sscanf(location, "R%dC%d", &row, &col) == 2) {
//                 String uartMessage = "R" + String(row) + ",C" + String(col);
//                 Serial.println(uartMessage); 
//                 Serial.print("Sent to Arduino via UART: ");
//                 Serial.println(uartMessage);
//             }
//         }
//     } else {
//         Serial.println("Full sync or update received from a client.");
//     }

//     server.send(200, "text/plain", "Data Synced OK");
// }

// Sửa đổi hàm handleDataSync trong file .ino
void handleDataSync() {
    if (server.method() != HTTP_POST) {
        server.send(405, "text/plain", "Method Not Allowed");
        return;
    }

    String body = server.arg("plain");
    DeserializationError error = deserializeJson(bookDataDoc, body);
    if (error) {
        server.send(400, "text/plain", "Invalid JSON");
        return;
    }

    // Chỉ cập nhật và lưu kho sách nếu hành động không phải là "Borrowing Done"
    const char* action = bookDataDoc["action"];
    if (strcmp(action, "Borrowing Done") != 0) {
        bookStockJson.clear(); 
        bookStockJson = bookDataDoc["book_stock"].as<JsonObject>(); 
        saveBookStock(); // Lưu lại dữ liệu
        Serial.println("--- Book Stock Updated on ESP ---");
        serializeJsonPretty(bookStockJson, Serial);
        Serial.println("\n---------------------------------");
    }
    
    Serial.print("Action from client: ");
    Serial.println(action);

    if (strcmp(action, "Confirmed Borrow") == 0) {
        const char* location = bookDataDoc["borrow_location"];
        Serial.printf("Confirmed Borrow at location: %s\n", location);
        if (location != nullptr) {
            int row, col;
            if (sscanf(location, "R%dC%d", &row, &col) == 2) {
                String uartMessage = "R" + String(row) + ",C" + String(col);
                Serial.println(uartMessage); 
                Serial.print("Sent to Arduino via UART: ");
                Serial.println(uartMessage);
            }
        }
    } 
    // --- BỔ SUNG LOGIC MỚI ---
    else if (strcmp(action, "Borrowing Done") == 0) {
        // Khi nhận được tín hiệu này, gửi "off" qua UART
        Serial.println("off");
        Serial.println("Sent 'off' signal to Arduino.");
    } 
    // --- KẾT THÚC BỔ SUNG ---
    else {
        Serial.println("Full sync or update received from a client.");
    }

    server.send(200, "text/plain", "Data Synced OK");
}

// ----------------------------------------------------------------------
// 4. SETUP (CÓ CHỈNH SỬA)
// ----------------------------------------------------------------------
void setup() {
    Serial.begin(115200);
    Serial.println("\nSetting up Smart Library...");

    // --- BỔ SUNG: KHỞI TẠO FILE HỆ THỐNG VÀ TẢI DỮ LIỆU ---
    if (!LittleFS.begin()) {
        Serial.println("An Error has occurred while mounting LittleFS");
        return;
    }
    loadBookStock(); // Tải dữ liệu từ file khi khởi động
    // ---------------------------------------------------------

    WiFi.softAP(ap_ssid, ap_password);
    Serial.print("AP started: ");
    Serial.println(WiFi.softAPIP());

    server.on("/", HTTP_GET, handleRoot);
    server.on("/data_sync", HTTP_POST, handleDataSync);
    server.on("/get_books", HTTP_GET, handleGetBooks);

    server.begin();
    Serial.println("Server started!");
}

// ----------------------------------------------------------------------
// 5. LOOP (KHÔNG ĐỔI)
// ----------------------------------------------------------------------
void loop() {
    server.handleClient();
}