/**
 * @file main-sender.cpp
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 * @brief Sender Source File from ESP32 (PlatformIO env: sender)
 *
 * Runs on the base-station ESP32. Reads the player's joystick and
 * broadcasts each (x, y) sample over ESP-NOW to the ESP32 on the car, which
 * runs main-receiver.cpp.
 * @version 0.0.1
 * @date December 1, 2023
 * 
 * @copyright Copyright (c) 2023
 */
#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

#include <iostream>
#include <pacman_config.h>

/**
 * @brief MAC Address of Receiver ESP32
 * 
 */
uint8_t broadcastAddress1[] = {0x30, 0xC6, 0xF7, 0x23, 0x8F, 0x10};

#define X_PIN 32 // X Pin of Joystick
#define Y_PIN 33 // Y Pin of Joystick

/**
 * @brief Data structure to be sent through Wifi
 * 
 */
typedef struct test_struct {
  int x;
  int y;
} test_struct;

test_struct joystick;

esp_now_peer_info_t peerInfo;

/**
 * @brief Callback function whenever data has been sent. Udpdates status.
 * 
 * @param mac_addr MAC address of the peer the packet was sent to
 * @param status Whether the packet was delivered
 */
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  char macStr[18];
  Serial.print("Packet to: ");
  // Copies the sender mac address to a string
  snprintf(macStr, sizeof(macStr), "%02x:%02x:%02x:%02x:%02x:%02x",
           mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
  Serial.print(macStr);
  Serial.print(" send status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

/**
 * @brief Setup function: joystick pins, Wi-Fi station mode, ESP-NOW, and the
 *        receiver registered as a peer.
 * 
 */
void setup() {
  Serial.begin(115200);

  // Initializes pins
  pinMode(X_PIN, INPUT_PULLUP);
  pinMode(Y_PIN, INPUT_PULLUP);

  // Sets up ESP32 as a Wifi Station
  WiFi.mode(WIFI_STA);
 
  // Initialize Wifi
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  /**
   * @brief Construct a new esp now register send cb object
   * 
   */
  esp_now_register_send_cb(OnDataSent);
   


  memcpy(peerInfo.peer_addr, broadcastAddress1, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
}

/**
 * @brief Main loop: read the joystick and send it to the receiver.
 * 
 */
void loop() {

  // Reads joystick values
  joystick.x = analogRead(X_PIN);
  joystick.y = analogRead(Y_PIN);

  // Prints joystick values to Serial console for debugging
  std::cout << "x: " << joystick.x << "\t";
  std::cout << "y: " << joystick.y << "\n";

  /**
   * @brief Returns succcess/fail result after sent data
   * 
   */
  esp_err_t result = esp_now_send(broadcastAddress1, (uint8_t *) &joystick, sizeof(test_struct));
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  }
  else {
    Serial.println("Error sending the data");
  }

}