/**
 * @file main-get_wifi_addr.cpp
 * @brief Print this ESP32's Wi-Fi MAC address (PlatformIO env: get_wifi_addr).
 *
 * Used to find the receiver's MAC address for main-sender.cpp. Code to set a
 * new MAC address is included but commented out.
 */
// Complete Instructions to Get and Change ESP MAC Address: https://RandomNerdTutorials.com/get-change-esp32-esp8266-mac-address-arduino/
#include <Arduino.h>
#include <iostream>
#include <string>

#include <WiFi.h>
#include <esp_wifi.h>

// Set your new MAC Address
uint8_t newMACAddress[] = {0x32, 0xAE, 0xA4, 0x07, 0x0D, 0x66};

/**
 * @brief Put the radio in station mode and print its MAC address.
 */
void setup(){
  Serial.begin(115200);
  Serial.println();
  delay(2000);
  
  WiFi.mode(WIFI_STA);
  
  Serial.print("[OLD] ESP32 Board MAC Address:  ");
  Serial.println(WiFi.macAddress());
  
  // ESP32 Board add-on before version < 1.0.5
  //esp_wifi_set_mac(ESP_IF_WIFI_STA, &newMACAddress[0]);
  
  // ESP32 Board add-on after version > 1.0.5
  /*
  esp_wifi_set_mac(WIFI_IF_STA, &newMACAddress[0]);
  
  Serial.print("[NEW] ESP32 Board MAC Address:  ");
  Serial.println(WiFi.macAddress());
  */
}
 
/** @brief Unused. */
void loop(){

}

/*
[OLD] ESP32 Board MAC Address:  08:D1:F9:34:98:A8 <-- Use this one
[NEW] ESP32 Board MAC Address:  32:AE:A4:07:0D:6
*/