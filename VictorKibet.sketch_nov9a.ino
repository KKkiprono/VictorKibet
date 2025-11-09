#include <SoftwareSerial.h>
#include <DHT.h>

// Pin Definitions
#define DHT_PIN 2         
#define RELAY_PIN 4       
#define DHT_TYPE DHT11

// Variables 
DHT dht(DHT_PIN, DHT_TYPE);
// GSM module connected to pins 7 (TX) and 8 (RX)
SoftwareSerial gsm(7, 8); 

float temperature_C;
bool sent_27_alert = false;
bool sent_33_alert = false;

// Declarations
void sendSMS(String message);
void printGSMResponse();

void setup() {
  Serial.begin(9600);
  gsm.begin(9600);    
  dht.begin();

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Ensure fan is OFF initially

  Serial.println("System starting up...");
  delay(2000);

  // Initialize GSM module 
  gsm.println("AT");
  delay(1000);
  gsm.println("AT+CMGF=1"); 
  delay(1000);
  gsm.println("AT+CNMI=2,1,0,0,0"); 
  delay(1000);
  printGSMResponse(); // Display GSM responses
  
  Serial.println("Monitoring temperature now.");
}

void loop() {
  temperature_C = dht.readTemperature();

  // Check for successful reading
  if (isnan(temperature_C)) {
    Serial.println("Error: Could not read temperature from DHT11!");
    delay(2000);
    return;
  }

  // Display temperature on Serial Monitor
  Serial.print("Current Temp: ");
  Serial.print(temperature_C);
  Serial.println(" °C");

  // 1. Fan Control Logic 
  if (temperature_C >= 27.0) {
    digitalWrite(RELAY_PIN, HIGH); // Temp is high, turn FAN ON
    Serial.println("Fan: ON");
  } else {
    digitalWrite(RELAY_PIN, LOW);  // Temp is low, turn FAN OFF
    Serial.println("Fan: OFF");
  }

  //  2. SMS Alert Logic
  // Alert 1: Temperature hits 27°C
  if (temperature_C >= 27.0 && !sent_27_alert) {
    sendSMS("Alert: Temp hit 27C. Fan is ON.");
    sent_27_alert = true;
  }

  // Alert 2: Temperature hits 33°C
  if (temperature_C >= 33.0 && !sent_33_alert) {
    sendSMS("Warning! Temp is 33C or higher!");
    sent_33_alert = true;
  }

  // Reset alert flags if temperature drops
  if (temperature_C < 26.0) {
    sent_27_alert = false;
    sent_33_alert = false;
  }

  // 3. Check for Incoming SMS
  if (gsm.available()) {
    Serial.write(gsm.read()); // Display incoming message bytes
  }

  delay(5000);
}

// Function to Send SMS via GSM 
void sendSMS(String message) {
  gsm.println("AT+CMGS=\"+254780380984\""); 
  delay(1000);
  gsm.println(message); // Send the text message
  delay(500);
  gsm.write(26); 
  delay(5000);
  Serial.println("SMS Sent: " + message);
}

// Function to Display Incoming GSM Data
void printGSMResponse() {
  while (gsm.available()) {
    Serial.write(gsm.read());
  }
}