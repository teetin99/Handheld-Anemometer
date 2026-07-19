volatile int Count = 0;   // bumped by the ISR on every magnet pass
int Tach = 4;              // hall sensor OUT

void IRAM_ATTR tachISR() {  // runs automatically on each falling edge
  Count++;
}

void setup() {
  Serial.begin(115200);
  pinMode(Tach, INPUT);     // external 10k pull-up already on the line
  attachInterrupt(digitalPinToInterrupt(Tach), tachISR, FALLING);
}

void loop() {
  delay(1000);              // let pulses accumulate for exactly-ish 1 s

  noInterrupts();           // grab the count without the ISR changing it mid-read
  int pulses = Count;
  Count = 0;
  interrupts();

  // one magnet on the blade = 1 pulse per revolution
  int rpm = pulses * 60;

  Serial.print("Pulses/s: ");
  Serial.print(pulses);
  Serial.print("   RPM: ");
  Serial.println(rpm);
}
                          