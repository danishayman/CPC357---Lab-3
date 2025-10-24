const int pirPin = 4;         // PIR sensor (Maker: Pin 4, NodeMCU: Pin 14)
const int ledPinG = 9;        // Green LED (Maker: Pin 9, NodeMCU: Pin 19) 
const int ledPinR = 10;       // Red LED (Maker: Pin 10, NodeMCU: Pin 18) 
const int relayPin = 39;      // Relay (Maker: Pin 39, NodeMCU: Pin 32) 
const int idleBuffer = 5000;  // Buffer before going into idle state in MS 

unsigned long currTime = millis();  // Placeholder for current time 
unsigned long prevTime = 0;         // Placeholder for last recorded time 
bool isActive = false;              // Flag value to keep track of the LED state 
bool flag = false;                  // Flag value to keep track of motor on/off

// Check if motion was detected, transition between red/green LEDs 
// Note: delay() doesn't work in the interrupt function 
void IRAM_ATTR motionDetect() { 
  flag = !flag; 
  isActive = true; 
  prevTime = millis(); 
  
  switch(flag) { 
    case true: 
      digitalWrite(ledPinG, HIGH); 
      digitalWrite(ledPinR, HIGH); 
      digitalWrite(relayPin, HIGH); 
      Serial.println("Someone's entering. Switching on the power..."); 
      break; 
    
    case false: 
      digitalWrite(ledPinG, LOW); 
      digitalWrite(ledPinR, HIGH); 
      digitalWrite(relayPin, LOW); 
      Serial.println("Someone's leaving. Switching off the power..."); 
      break; 
    
    default: 
      Serial.println("An issue occurred at the interrupt function call"); 
  } 
} 

void setup() { 
  Serial.begin(9600); // Initiate serial communication 
  
  // Set the sensor and LED pin mode 
  pinMode(pirPin, INPUT); 
  pinMode(ledPinG, OUTPUT); 
  pinMode(ledPinR, OUTPUT); 
  pinMode(relayPin, OUTPUT); 
  
  // Set the default behaviour for the components 
  digitalWrite(ledPinG, LOW);
  digitalWrite(ledPinR, HIGH);
  digitalWrite(relayPin, LOW);
  
  // Function call when an external interrupt occurs 
  // Note: mode RISING = triggers when the pin goes from low to high 
  attachInterrupt(digitalPinToInterrupt(pirPin), motionDetect, RISING);
} 

void loop() { 
  currTime = millis(); 
  if(isActive && ((currTime - prevTime) > idleBuffer)) { 
    isActive = false; 
    digitalWrite(ledPinR, LOW); 
    Serial.println("Red LED entering idle mode..."); 
  } 
}
