#include <SoftwareSerial.h>

SoftwareSerial sim900(10, 11); // RX, TX

const int irSensor = 2;
const int buzzerPin = 3;       

int lastState = HIGH;          
int currentState;

String phoneNumber = "+919763358981";

unsigned long detectionTime = 0;
unsigned long lastSMS = 0;

bool motionActive = false;
bool callMade = false;

void setup() {
  pinMode(irSensor, INPUT);
  pinMode(buzzerPin, OUTPUT);  
  digitalWrite(buzzerPin, LOW); 

  Serial.begin(9600);
  sim900.begin(9600);

  Serial.println("System Ready...");
  
  // GSM Module startup delay
  delay(20000);

  // Check GSM communication
  sim900.println("AT");
  delay(1000);
}

void loop() {

  currentState = digitalRead(irSensor);

  if (currentState == LOW && lastState == HIGH) {

    Serial.println("Motion Detected! Starting Emergency Cycle...");

    motionActive = true;
    detectionTime = millis();
    lastSMS = 0;
    callMade = false;
  }

  if (motionActive) {
    handleAlerts();
  }

  lastState = currentState;
}

void handleAlerts() {

  unsigned long currentTime = millis();

  // SMS Condition
  if ((currentTime - detectionTime) <= 60000) {

    if ((currentTime - lastSMS) >= 10000 || lastSMS == 0) {

      sendSMS(); 

      lastSMS = currentTime;
    }
  }

  // Call Condition
  else if ((currentTime - detectionTime) > 60000 && !callMade) {

    makeCall(); 

    callMade = true;
  }

  // Reset System
  else if ((currentTime - detectionTime) > 120000) {

    Serial.println("Cycle Complete. Resetting System...");
    motionActive = false;
  }
}

void sendSMS() {

  Serial.println("Sending SMS... Buzzer ON");
  
  digitalWrite(buzzerPin, HIGH); 

  sim900.println("AT+CMGF=1");
  delay(1000);

  sim900.print("AT+CMGS=\"");
  sim900.print(phoneNumber);
  sim900.println("\"");

  delay(1000);

  sim900.println("EMERGENCY ALERT! Motion detected in secured area.");

  delay(1000);

  sim900.write(26);

  delay(5000); 

  digitalWrite(buzzerPin, LOW);  
  Serial.println("SMS Sent. Buzzer OFF");
}


void makeCall() {

  Serial.println("Calling... Fast Beeping Started!");

  sim900.print("ATD");
  sim900.print(phoneNumber);
  sim900.println(";");


  for (int i = 0; i < 150; i++) {
    digitalWrite(buzzerPin, HIGH); 
    delay(100);                    
    digitalWrite(buzzerPin, LOW);  
    delay(100);                  
  }

  
  sim900.println("ATH");

  Serial.println("Call Ended. Fast Beeping Stopped.");
}
