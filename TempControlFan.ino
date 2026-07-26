int tempPin = A0;      // TMP36 output
int fanPin = 9;        // Transistor base + LED indicator

float thresholdTemp = 30.0;   // Temperature threshold in °C

void setup() {
  pinMode(fanPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int adcValue = analogRead(tempPin);       // Read input temperature

  // Convert ADC value to voltage
  float voltage = adcValue * (5.0 / 1023.0);

  // TMP36: 10 mV/°C with 500 mV offset
  float temperature = (voltage - 0.5) * 100.0;

  // Display values for verification
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  // Control logic
  if (temperature >= thresholdTemp) {
    digitalWrite(fanPin, HIGH);   // Motor ON + LED ON
  } else {
    digitalWrite(fanPin, LOW);    // Motor OFF + LED OFF
  }

  delay(500);   // Stability delay
}