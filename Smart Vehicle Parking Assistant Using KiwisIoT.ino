#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// Wi-Fi Credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Topic ID
const char* topic = "YOUR_TOPIC_ID";

// HC-SR04 Sensor Pins
#define TRIG_PIN D5
#define ECHO_PIN D6

// Active Buzzer Pin
#define BUZZER_PIN D7

// Parking Distance Thresholds
const float SAFE_DISTANCE = 100.0;
const float STOP_DISTANCE = 50.0;

// Buzzer Timing
unsigned long lastBuzzerToggle = 0;
const unsigned long buzzerInterval = 300;

bool buzzerState = false;

// Cloud Update Timing
unsigned long lastSendTime = 0;
const unsigned long sendInterval = 5000;

// Distance and Parking Status
float distanceCM = -1.0;

String parkingStatus = "SENSOR ERROR";

int buzzerStatus = 0;

// KiwisIoT Object
KiwisIoT kiwisiot(ssid, pass, topic);


// Measure Distance Using HC-SR04
float measureDistance() {

  // Trigger LOW before measurement
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  // Send 10 microsecond trigger pulse
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read Echo Duration
  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000UL);

  // Check Sensor Timeout
  if (duration == 0) {
    return -1.0;
  }

  // Calculate Distance in Centimeters
  float distance =
    (duration * 0.0343) / 2.0;

  return distance;
}


// Determine Parking Condition
void determineParkingStatus() {

  if (distanceCM < 0) {

    parkingStatus = "SENSOR ERROR";

  }
  else if (distanceCM > SAFE_DISTANCE) {

    parkingStatus = "SAFE DISTANCE";

  }
  else if (distanceCM > STOP_DISTANCE) {

    parkingStatus = "APPROACHING";

  }
  else {

    parkingStatus = "STOP";

  }
}


// Control Buzzer Based on Distance
void controlBuzzer() {

  if (distanceCM < 0 ||
      distanceCM > SAFE_DISTANCE) {

    // Sensor error or safe distance
    buzzerState = false;

    digitalWrite(BUZZER_PIN, LOW);

    buzzerStatus = 0;

  }

  else if (distanceCM > STOP_DISTANCE) {

    // Intermittent warning
    if (millis() - lastBuzzerToggle >=
        buzzerInterval) {

      lastBuzzerToggle = millis();

      buzzerState = !buzzerState;

      digitalWrite(
        BUZZER_PIN,
        buzzerState ? HIGH : LOW
      );

    }

    buzzerStatus = 1;

  }

  else {

    // Continuous warning
    buzzerState = true;

    digitalWrite(BUZZER_PIN, HIGH);

    buzzerStatus = 1;

  }
}


// Display Information in Serial Monitor
void displayParkingInformation() {

  Serial.println();

  Serial.println(
    "------ SMART VEHICLE PARKING ------"
  );

  if (distanceCM >= 0) {

    Serial.print("Distance: ");

    Serial.print(distanceCM, 2);

    Serial.println(" cm");

  }
  else {

    Serial.println("Distance: SENSOR ERROR");

  }

  Serial.print("Parking Status: ");

  Serial.println(parkingStatus);

  Serial.print("Buzzer Status: ");

  Serial.println(
    buzzerStatus ? "ON" : "OFF"
  );

  Serial.println(
    "-----------------------------------"
  );
}


// Send Data to KiwisIoT
void sendToKiwisIoT() {

  // Channel 0: Distance in centimeters
  if (distanceCM >= 0) {

    kiwisiot.send("0", distanceCM);

  }

  // Channel 1: Parking Condition
  kiwisiot.send("1", parkingStatus);

  // Channel 2: Buzzer Status
  kiwisiot.send("2", buzzerStatus);

  Serial.println("KiwisIoT Data Transmission");

}


// Setup
void setup() {

  Serial.begin(115200);

  // Configure Ultrasonic Sensor Pins
  pinMode(TRIG_PIN, OUTPUT);

  pinMode(ECHO_PIN, INPUT);

  // Configure Buzzer
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);

  digitalWrite(BUZZER_PIN, LOW);

  Serial.println();

  Serial.println(
    "Smart Vehicle Parking Assistant"
  );

  Serial.println("Initializing...");

  // Initialize KiwisIoT
  kiwisiot.begin();

  Serial.println("System Ready");

}


// Main Loop
void loop() {

  // Maintain KiwisIoT Communication
  kiwisiot.run();

  // Measure Obstacle Distance
  distanceCM = measureDistance();

  // Determine Parking Condition
  determineParkingStatus();

  // Control Buzzer
  controlBuzzer();

  // Display Sensor Information
  displayParkingInformation();

  // Send Data Every Five Seconds
  if (millis() - lastSendTime >= sendInterval) {

    lastSendTime = millis();

    sendToKiwisIoT();

  }

  delay(50);

}