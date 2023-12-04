#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

#include <iostream>
#include <pacman_config.h>

// REPLACE WITH YOUR ESP RECEIVER'S MAC ADDRESS
uint8_t broadcastAddress1[] = {0x30, 0xC6, 0xF7, 0x23, 0x8F, 0x10};
//uint8_t broadcastAddress2[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
//uint8_t broadcastAddress2[] = {0x32, 0xAE, 0xA4, 0x07, 0x0D, 0x66};

//#define SW_PIN 27
#define X_PIN 32
#define Y_PIN 33


typedef struct test_struct {
  int x;
  int y;
} test_struct;

test_struct joystick;

esp_now_peer_info_t peerInfo;

// callback when data is sent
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

 
void setup() {
  Serial.begin(115200);

  pinMode(X_PIN, INPUT_PULLUP);
  pinMode(Y_PIN, INPUT_PULLUP);

  WiFi.mode(WIFI_STA);
 
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  esp_now_register_send_cb(OnDataSent);
   

  // register first peer  
  memcpy(peerInfo.peer_addr, broadcastAddress1, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
  //// register second peer  
  //memcpy(peerInfo.peer_addr, broadcastAddress2, 6);
  //if (esp_now_add_peer(&peerInfo) != ESP_OK){
  //  Serial.println("Failed to add peer");
  //  return;
  //}

}
 
void loop() {
  
  /*for (int i = pacman_config::pwmLimits.ANALOG_MIN; i < pacman_config::pwmLimits.ANALOG_MAX; i++)
  {
    joystick.x = 0;
    joystick.y = i;
    esp_err_t result = esp_now_send(0, (uint8_t *) &joystick, sizeof(test_struct));
    std::cout << "result: " << result << "\t";

    if (result == ESP_OK) {
      Serial.println("Sent with success");
    }
    else {
      Serial.println("Error sending the data");
    }
    std::cout << "result: " << result << "\t";
    std::cout << "x: " << joystick.x << "\t";
    std::cout << "y: " << joystick.y << "\n";

  }
  for (int i = pacman_config::pwmLimits.ANALOG_MIN; i < pacman_config::pwmLimits.ANALOG_MAX; i++)
  {
    joystick.x = 0;
    joystick.y = i;
    esp_err_t result = esp_now_send(0, (uint8_t *) &joystick, sizeof(test_struct));
    
    if (result == ESP_OK) {
      Serial.println("Sent with success");
    }
    else {
      Serial.println("Error sending the data");
    }
    
    std::cout << "x: " << joystick.x << "\t";
    std::cout << "y: " << joystick.y << "\n";

  }
  for (int i = pacman_config::pwmLimits.ANALOG_MAX; i > pacman_config::pwmLimits.ANALOG_MAX; i--)
  {
    joystick.x = i;
    joystick.y = i;
    esp_err_t result = esp_now_send(0, (uint8_t *) &joystick, sizeof(test_struct));
    
    if (result == ESP_OK) {
      Serial.println("Sent with success");
    }
    else {
      Serial.println("Error sending the data");
    }
    
    std::cout << "x: " << joystick.x << "\t";
    std::cout << "y: " << joystick.y << "\n";

  }

  joystick.x = 1; // map(analogRead(X_PIN), 0, 4095, 0, 1023);
  joystick.y = 2; //map(analogRead(Y_PIN), 0, 4095, 0, 1023);
  */


  joystick.x = analogRead(X_PIN);
  joystick.y = analogRead(Y_PIN);

  std::cout << "x: " << joystick.x << "\t";
  std::cout << "y: " << joystick.y << "\n";

  esp_err_t result = esp_now_send(broadcastAddress1, (uint8_t *) &joystick, sizeof(test_struct));

  if (result == ESP_OK) {
    Serial.println("Sent with success");
  }
  else {
    Serial.println("Error sending the data");
  }

  /* 
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  }
  else {
    Serial.println("Error sending the data");
  }
  */
  //delay(500);

}