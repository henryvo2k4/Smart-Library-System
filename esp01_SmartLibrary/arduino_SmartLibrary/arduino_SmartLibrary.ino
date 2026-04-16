#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

SoftwareSerial mp3Serial(2, 3); // RX, TX (Arduino nhận tại D10, gửi tại D11)
DFRobotDFPlayerMini myDFPlayer;

// --- PHẦN CẤU HÌNH TRUNG TÂM ---
// 1. Định nghĩa kích thước ma trận LED
const int NUM_ROWS = 4;
const int NUM_COLS = 2;

// 2. Định nghĩa ma trận chân LED theo đúng vị trí vật lý
//    ledMatrix[hàng][cột] = số_chân_cắm
//    LƯU Ý: Mảng bắt đầu từ 0, nên hàng 1 là index 0, cột 1 là index 0
int ledMatrix[NUM_ROWS][NUM_COLS] = {
  { 4, 16 },  // Hàng 0: Chân 2 (Cột 1), Chân 3 (Cột 2)
  { 5, 17 },  // Hàng 1: Chân 4 (Cột 1), Chân 5 (Cột 2)
  { 6, 18 },  // Hàng 2: Chân 6 (Cột 1), Chân 7 (Cột 2)
  { 7, 19 }   // Hàng 3: Chân 8 (Cột 1), Chân 9 (Cột 9)
};
// ------------------------------------


// --- Hàm tiện ích để tắt tất cả các đèn LED ---
void turnOffAllLeds() {
  Serial.println("Turning all LEDs OFF.");
  // Dùng vòng lặp lồng nhau để duyệt qua toàn bộ ma trận
  for (int r = 0; r < NUM_ROWS; r++) {
    for (int c = 0; c < NUM_COLS; c++) {
      digitalWrite(ledMatrix[r][c], HIGH);
    }
  }
}

void setup() {
  Serial.begin(115200);
  mp3Serial.begin(9600);

  Serial.println("Đang khởi động DFPlayer Mini...");

  if (!myDFPlayer.begin(mp3Serial)) {
    Serial.println("❌ Không tìm thấy DFPlayer Mini. Kiểm tra kết nối!");
    while (true);
  }

  Serial.println("✅ DFPlayer Mini sẵn sàng!");
  myDFPlayer.volume(30); // âm lượng: 0–30
  //myDFPlayer.play(1);    // phát file 0001.mp3

  // Dùng vòng lặp để cài đặt tất cả các chân LED thành OUTPUT
  for (int r = 0; r < NUM_ROWS; r++) {
    for (int c = 0; c < NUM_COLS; c++) {
      pinMode(ledMatrix[r][c], OUTPUT);
    }
  }

  turnOffAllLeds();
  Serial.println("Arduino Receiver Ready!");
  Serial.println("Waiting for book location from ESP-01...");
}

void loop() {
  if (Serial.available() > 0) {
    String receivedData = Serial.readStringUntil('\n');
    receivedData.trim();

    // Xử lý tín hiệu vị trí "Rx,Cy"
    if (receivedData.startsWith("R") && receivedData.indexOf(",C") > 0) {
      Serial.print("Book Location Received: ");
      Serial.println(receivedData);

      // Tắt tất cả các đèn cũ trước khi bật đèn mới
      turnOffAllLeds();

      // Phân tích chuỗi để lấy số hàng (row) và cột (col)
      int commaIndex = receivedData.indexOf(',');
      String rowStr = receivedData.substring(1, commaIndex);
      String colStr = receivedData.substring(commaIndex + 2);

      int row = rowStr.toInt();
      int col = colStr.toInt();

      myDFPlayer.play(5);
      if (row >= 1 && row <= NUM_ROWS && col >= 1 && col <= NUM_COLS) {
        int SangKe = ledMatrix[row - 1][col - 1];
        int targetPin = ledMatrix[row][col - 1];
        Serial.print("Blinking LED at pin: ");
        Serial.println(targetPin);
        unsigned long start = millis();
        while (millis() - start < 5000) {  // trong 5 giây
          digitalWrite(targetPin, LOW);
          digitalWrite(SangKe, LOW);
          delay(250);  // sáng 0.25 giây
          digitalWrite(targetPin, HIGH);
          digitalWrite(SangKe, HIGH);
          delay(250);  // tắt 0.25 giây
        }
        turnOffAllLeds();
        myDFPlayer.play(row);
        delay(750);
        myDFPlayer.play(6);
        delay(1500);
        myDFPlayer.play(col);
        Serial.print("Turning ON LED at pin: ");
        Serial.println(targetPin);
        digitalWrite(targetPin, LOW);

      } else {
        Serial.println("Warning: Received location is out of range.");
      }
      
    }
    // Xử lý tín hiệu "off"
    else if (receivedData.equals("off")) {
      Serial.println("Received 'off' signal.");
      turnOffAllLeds();
    }
  }
}