/**
 * @file main-receiver.cpp
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 * @brief Receiver source file for ESP32 (PlatformIO env: receiver)
 *
 * Runs on the ESP32 mounted on the car. Each ESP-NOW packet from
 * main-sender.cpp carries a joystick (x, y) sample, which is passed straight
 * to Pacman::move2() to drive the motors.
 * @version 0.0.1
 * @date December 1, 2023
 * 
 * @copyright Copyright (c) 2023
 * 
 */
#include <Arduino.h>
#include <vector>
#include <esp_now.h>
#include <WiFi.h>

#include <pacman_config.h>
#include <pacman.h>


/**
 * @brief Data structure to be received from Sender ESP32
 * 
 */
typedef struct test_struct {
  int x;
  int y;
} test_struct;

// Create a struct_message called message
test_struct message;

// List of pacmans
std::vector<Pacman*> pacmans;

/**
 * @brief Callback function whenever data is received
 * 
 * @param mac MAC address of the sender
 * @param incomingData Raw packet bytes (a test_struct)
 * @param len Packet length in bytes
 */
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&message, incomingData, sizeof(message));
  //Serial.print("Bytes received: ");
  //Serial.println(len);
  Serial.print("X: ");
  Serial.print(message.x);
  Serial.print("\t");
  Serial.print("Y: ");
  Serial.println(message.y);
  pacmans[0]->move2(message.x, message.y);
}
 
/**
 * @brief Create the car, start Wi-Fi station mode and ESP-NOW, and register
 *        the receive callback.
 */
void setup() {
  
  // Initialize Serial Monitor
  Serial.begin(115200);
  
  // Add vehicle
  pacmans.push_back(new Pacman(pacman_config::playerOne.IN1_A_PIN,
                              pacman_config::playerOne.IN2_A_PIN,
                              pacman_config::playerOne.PWM_A_PIN,
                              pacman_config::playerOne.IN1_B_PIN,
                              pacman_config::playerOne.IN2_B_PIN,
                              pacman_config::playerOne.PWM_B_PIN,
                              pacman_config::playerOne.STANDBY_PIN
                            ));

  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  // Once ESPNow is successfully Init, we will register for recv CB to
  // get recv packer info
  esp_now_register_recv_cb(OnDataRecv);
}
 
/**
 * @brief Nothing to do: all work happens in OnDataRecv().
 */
void loop() {

}