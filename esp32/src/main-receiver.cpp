#include <Arduino.h>
#include <vector>
#include <esp_now.h>
#include <WiFi.h>

#include <pacman_config.h>
#include <pacman.h>


// Structure example to receive data
// Must match the sender structure
typedef struct test_struct {
  int x;
  int y;
} test_struct;

// Create a struct_message called message
test_struct message;

// List of pacmans
std::vector<Pacman*> pacmans;

// callback function that will be executed when data is received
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
 
void loop() {

}