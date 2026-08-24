#include <VirtualWire.h>

// Hardware Pin Definitions
const int potPin = A0;        // Potentiometer analog input pin
const int transmitPin = 12;   // RF Transmitter DATA pin

void setup() {
  Serial.begin(9600);
  
  // Initialize VirtualWire RF Transmitter at 2000 bits per sec
  vw_setup(2000); 
  vw_set_tx_pin(transmitPin); 
  
  Serial.println("RF Speed Limit Transmitter Station Initialized.");
}

void loop() {
  // Read analog potentiometer value (0 - 1023)
  int potValue = analogRead(potPin);
  
  // Map potentiometer value to vehicle PWM speed limit (77 - 153)
  int speedLimit = map(potValue, 0, 1023, 77, 153);
  
  Serial.print("Transmitting Zone Speed Limit: ");
  Serial.println(speedLimit);
  
  // Prepare 1-byte payload buffer
  uint8_t buffer[1];
  buffer[0] = speedLimit;
  
  // Broadcast RF message packet
  vw_send(buffer, 1);
  vw_wait_tx(); // Wait until the full packet is transmitted over the air
  
  delay(100);   // Short delay between RF broadcasts
}
