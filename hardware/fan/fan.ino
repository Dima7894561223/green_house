/*
  Arduino Uno: приём команд от ESP32 через SoftwareSerial
  Управление вентилятором на пине 11
*/

#include <SoftwareSerial.h>

// SoftwareSerial: RX=pin2, TX=pin3 (чтобы не мешать USB-Serial) [[40]][[43]]
SoftwareSerial espSerial(2, 3);  // RX, TX

#define FAN_PIN 11

void setup() {
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);  // Старт: вентилятор выключен
  
  Serial.begin(9600);           // Для отладки через USB
  espSerial.begin(9600);        // Связь с ESP32
  
  Serial.println("Arduino ready. Waiting for commands...");
}

void loop() {
  // Проверяем, пришла ли команда от ESP32
  if (espSerial.available()) {
    char cmd = espSerial.read();
    
    if (cmd == '1') {
      digitalWrite(FAN_PIN, HIGH);  // Включаем вентилятор
      Serial.println("✅ Fan ON");
    }
    else if (cmd == '0') {
      digitalWrite(FAN_PIN, LOW);   // Выключаем вентилятор
      Serial.println("❌ Fan OFF");
    }
  }
  
  // Небольшая задержка для стабильности
  delay(10);
}