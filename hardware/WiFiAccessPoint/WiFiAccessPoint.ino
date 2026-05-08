/*
  ESP32 Web-интерфейс для управления вентилятором через Arduino
  Исправлено: используем встроенный Serial2 без повторного объявления
*/

#include <Arduino.h>
#include <WiFi.h>
#include <NetworkClient.h>
#include <WiFiAP.h>

// Настройки Wi-Fi AP
const char *ssid = "green house";
const char *password = "smart home";

// Пины UART2 для связи с Arduino [[47]][[49]]
#define RXD2 16  // GPIO16 — RX (приём)
#define TXD2 17  // GPIO17 — TX (передача)

// ❌ НЕ объявляем HardwareSerial Serial2(2) — он уже есть в ядре!

NetworkServer server(80);

void setup() {
  Serial.begin(115200);
  
  // ✅ Инициализируем встроенный Serial2 с нужными пинами
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  
  Serial.println("\nConfiguring access point...");
  
  if (!WiFi.softAP(ssid, password)) {
    log_e("Soft AP creation failed.");
    while (1);
  }
  
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());
  server.begin();
  Serial.println("Server started. Connect to 'green house' and open 192.168.4.1");
}

void loop() {
  NetworkClient client = server.accept();
  
  if (client) {
    Serial.println("New Client.");
    String currentLine = "";
    
    while (client.connected() && client.available()) {
      char c = client.read();
      Serial.write(c);
      
      if (c == '\n') {
        if (currentLine.length() == 0) {
          client.println("HTTP/1.1 200 OK");
          client.println("Content-type:text/html");
          client.println();
          client.println("<!DOCTYPE html><html><body>");
          client.println("<h2>🌬️ Управление вентилятором</h2>");
          client.print("Click <a href=\"/H\"><button style='font-size:20px;padding:10px 20px;background:#4CAF50;color:white;border:none;border-radius:5px;'>ВКЛЮЧИТЬ</button></a><br><br>");
          client.print("Click <a href=\"/L\"><button style='font-size:20px;padding:10px 20px;background:#f44336;color:white;border:none;border-radius:5px;'>ВЫКЛЮЧИТЬ</button></a><br>");
          client.println("</body></html>");
          client.println();
          break;
        } else {
          currentLine = "";
        }
      } else if (c != '\r') {
        currentLine += c;
      }
      
      // Обработка команд
      if (currentLine.endsWith("GET /H")) {
        Serial2.write('1');  // ✅ Используем встроенный Serial2
        Serial.println("→ Sent ON to Arduino");
      }
      if (currentLine.endsWith("GET /L")) {
        Serial2.write('0');
        Serial.println("→ Sent OFF to Arduino");
      }
    }
    client.stop();
    Serial.println("Client Disconnected.");
  }
}