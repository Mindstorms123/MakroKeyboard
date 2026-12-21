const char* cmds[] = {"VOL_UP","VOL_DOWN","COPY","PASTE","WIN_SH_S","WIN_SH_N"};
bool lastState[6] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};
unsigned long pressTime[6] = {0};

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32-C3 CONTINUOUS HOLD");
  for(int i=4; i<=9; i++) pinMode(i, INPUT_PULLUP);
}

void loop() {
  for(int i=0; i<6; i++) {
    int pin = 4 + i;
    bool state = digitalRead(pin);
    
    if(state == LOW && lastState[i] == HIGH) {
      // IMMEDIATES ERSTES EVENT!
      pressTime[i] = millis();
      Serial.println(cmds[i]);  // Sofort 1x!
    }
    else if(state == LOW && lastState[i] == LOW) {
      // CONTINUOUS HOLD: ALLE 80ms senden!
      unsigned long holdTime = millis() - pressTime[i];
      if(i < 2 && holdTime > 300 && (holdTime % 80) < 10) {
        Serial.print(cmds[i]);
        Serial.println("_CONT");
      }
    }
    else if(state == HIGH && lastState[i] == LOW) {
      // Losgelassen - nichts
    }
    
    lastState[i] = state;
  }
  delay(10);
}
