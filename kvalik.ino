// Умный дом - ATmega328p
// Управление через Serial Monitor

// Пины
#define DHT_PIN 8          // PB0 - DHT22
#define BUZZER_PIN 10      // PB4 - Зуммер
#define SER_PIN 9          // PB1 - 74HC595 Data
#define CLK_PIN 11         // PB2 - 74HC595 Clock
#define LATCH_PIN 12       // PB3 - 74HC595 Latch
#define POT_PIN A0         // PA0 - Потенциометр (ADC)

// Состояния реле
bool relayState[4] = {false, false, false, false};

void setup() {
  Serial.begin(9600);
  
  pinMode(DHT_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(SER_PIN, OUTPUT);
  pinMode(CLK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);
  pinMode(POT_PIN, INPUT);
  
  digitalWrite(BUZZER_PIN, LOW);
  updateRelays();
  
  Serial.println("Smart Home System Ready");
  Serial.println("Commands:");
  Serial.println("  T - Read temperature");
  Serial.println("  L - Read light (potentiometer)");
  Serial.println("  R1-R4 ON/OFF - Control relays");
  Serial.println("  B ON/OFF - Buzzer control");
  Serial.println("  ALL ON/OFF - All relays");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    
    if (cmd == "T") {
      readTemperature();
    }
    else if (cmd == "L") {
      readLight();
    }
    else if (cmd.startsWith("R")) {
      controlRelay(cmd);
    }
    else if (cmd.startsWith("B")) {
      controlBuzzer(cmd);
    }
    else if (cmd.startsWith("ALL")) {
      controlAllRelays(cmd);
    }
  }
}

// Чтение температуры (упрощённо для DHT22)
void readTemperature() {
  // В Proteus DHT22 может не работать, используем заглушку
  float temp = 25.0;
  float humidity = 60.0;
  
  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.println(" °C");
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");
}

// Чтение освещённости (потенциометр)
void readLight() {
  int value = analogRead(POT_PIN);
  float voltage = value * (5.0 / 1023.0);
  int lux = map(value, 0, 1023, 0, 1000);
  
  Serial.print("ADC Value: ");
  Serial.println(value);
  Serial.print("Voltage: ");
  Serial.print(voltage);
  Serial.println(" V");
  Serial.print("Light: ");
  Serial.print(lux);
  Serial.println(" lux");
}

// Управление отдельным реле
void controlRelay(String cmd) {
  int relayNum = cmd.substring(1, 2).toInt() - 1;
  
  if (relayNum >= 0 && relayNum < 4) {
    if (cmd.endsWith("ON")) {
      relayState[relayNum] = true;
      Serial.print("Relay ");
      Serial.print(relayNum + 1);
      Serial.println(" ON");
    }
    else if (cmd.endsWith("OFF")) {
      relayState[relayNum] = false;
      Serial.print("Relay ");
      Serial.print(relayNum + 1);
      Serial.println(" OFF");
    }
    updateRelays();
  }
}

// Управление зуммером
void controlBuzzer(String cmd) {
  if (cmd.endsWith("ON")) {
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("Buzzer ON");
  }
  else if (cmd.endsWith("OFF")) {
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("Buzzer OFF");
  }
}

// Управление всеми реле
void controlAllRelays(String cmd) {
  bool state = cmd.endsWith("ON");
  
  for (int i = 0; i < 4; i++) {
    relayState[i] = state;
  }
  
  updateRelays();
  
  Serial.print("All relays ");
  Serial.println(state ? "ON" : "OFF");
}

// Обновление состояния реле через 74HC595
void updateRelays() {
  digitalWrite(LATCH_PIN, LOW);
  
  byte data = 0;
  for (int i = 0; i < 4; i++) {
    if (relayState[i]) {
      data |= (1 << i);
    }
  }
  
  shiftOut(SER_PIN, CLK_PIN, MSBFIRST, data);
  digitalWrite(LATCH_PIN, HIGH);
}
