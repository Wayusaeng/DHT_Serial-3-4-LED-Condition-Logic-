#include <Arduino.h>
#include <DHT.h>  // <--- เพิ่มบรรทัดนี้ลงไป
#include <Adafruit_Sensor.h> // <--- แนะนำให้เพิ่มตัวนี้ด้วย (เผื่อจำเป็นต้องใช้ Driver กลาง)

// กำหนดขา Pin ตามที่คุณระบุ
#define DHTPIN D4     // ขา Data ของ DHT11 ต่อที่ D4
#define DHTTYPE DHT11 // กำหนดรุ่นเซนเซอร์เป็น DHT11

#define LED_GREEN D5  
#define LED_RED D6  

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600); // เริ่มต้น Serial Monitor
  dht.begin();        // เริ่มต้นการทำงานของ DHT
  
  // กำหนดให้ขา LED เป็น Output
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  
  Serial.println("System Start...");
}

void loop() {
  delay(2000); // หน่วงเวลา 2 วินาที (DHT11 ควรอ่านค่าทุกๆ 2 วินาที)

  // อ่านค่าอุณหภูมิ
  float temp = dht.readTemperature();

  // เช็คว่าอ่านค่าได้หรือไม่
  if (isnan(temp)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // แสดงค่าอุณหภูมิปัจจุบันใน Serial Monitor
  Serial.print("อุณหภูมิปัจจุบัน: ");
  Serial.print(temp);
  Serial.println(" °C");

  // --- ส่วนเงื่อนไข Logic ---
  
  // กรณี 1: สถานะปกติ (อุณหภูมิ <= 30)
  if (temp <= 30) {
    digitalWrite(LED_GREEN, HIGH); // ไฟเขียวติด
    digitalWrite(LED_RED, LOW);    // ไฟแดงดับ
  } 
  // กรณี 2: สถานะแจ้งเตือน (อุณหภูมิ > 30)
  else {
    digitalWrite(LED_GREEN, LOW);  
    digitalWrite(LED_RED, HIGH);   
    Serial.println("WARNING: High Temp!"); // แสดงข้อความแจ้งเตือน
  }
}