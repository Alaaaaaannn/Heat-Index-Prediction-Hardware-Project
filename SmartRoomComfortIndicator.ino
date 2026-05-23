#include <DHT.h>      
#define DHTPIN       2    // DHT11 data pin connected to D2
#define GREEN_LED    8    // Green  LED connected to D8
#define YELLOW_LED   9    // Yellow LED connected to D9
#define RED_LED     10    // Red    LED connected to D10
#define DHTTYPE  DHT11    // We are using DHT11 (not DHT22)
DHT dht(DHTPIN, DHTTYPE); // Create DHT sensor object

// "Comfortable" range
const float TEMP_COMFORT_LOW  = 22.0;  // °C
const float TEMP_COMFORT_HIGH = 28.0;  // °C
const float HUM_COMFORT_LOW   = 40.0;  // %
const float HUM_COMFORT_HIGH  = 60.0;  // %

// "Moderate" range (slightly outside comfortable)
const float TEMP_MODERATE_LOW  = 18.0; // °C
const float TEMP_MODERATE_HIGH = 32.0; // °C
const float HUM_MODERATE_LOW   = 30.0; // %
const float HUM_MODERATE_HIGH  = 70.0; // %

// Reading Interval
const unsigned long READ_INTERVAL = 2000; // 2 seconds (DHT11 min)

// Enumeration for comfort levels
enum ComfortLevel {
  COMFORTABLE,    // Green  LED
  MODERATE,       // Yellow LED
  UNCOMFORTABLE   // Red    LED
};

// Runs once when the Arduino powers on / resets
void setup() {
  // 1. Start serial communication at 9600 baud
  Serial.begin(9600);
  Serial.println(F("========================================"));
  Serial.println(F("   Smart Room Comfort Indicator"));
  Serial.println(F("========================================"));
  Serial.println();
  // 2. Configure LED pins as outputs
  pinMode(GREEN_LED,  OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED,    OUTPUT);
  // 3. Turn all LEDs off initially
  turnOffAllLEDs();
  // 4. Initialize the DHT sensor
  dht.begin();
  Serial.println(F("DHT11 sensor initialized. Waiting for first reading..."));
  Serial.println();
}
// Runs repeatedly after setup()
void loop() {
  // Step 1: Read sensor data
  float humidity    = dht.readHumidity();       // Read humidity (%)
  float temperature = dht.readTemperature();    // Read temperature (°C)
  // Step 2: Validate readings
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println(F("⚠  Error: Failed to read from DHT11 sensor!"));
    Serial.println(F("   Check wiring and try again."));
    Serial.println();
    blinkErrorLED();   // Visual error indicator
    delay(READ_INTERVAL);
    return;            // Skip this loop iteration
  }
  // Step 3: Classify the comfort level
  ComfortLevel level = classifyComfort(temperature, humidity);
  // Step 4: Update LEDs
  updateLEDs(level);
  // Step 5: Print results to Serial Monitor 
  printReadings(temperature, humidity, level);
  // Step 6: Wait before next reading
  delay(READ_INTERVAL);
}
/*
 *  Determines the comfort level based on temp & humidity.
 *  Returns: COMFORTABLE, MODERATE, or UNCOMFORTABLE */
ComfortLevel classifyComfort(float temp, float hum) {
  // Check "Comfortable" range first (tightest window)
  if (temp >= TEMP_COMFORT_LOW  && temp <= TEMP_COMFORT_HIGH &&
      hum  >= HUM_COMFORT_LOW   && hum  <= HUM_COMFORT_HIGH) {
    return COMFORTABLE;
  }
  // Check "Moderate" range (wider window)
  if (temp >= TEMP_MODERATE_LOW  && temp <= TEMP_MODERATE_HIGH &&
      hum  >= HUM_MODERATE_LOW   && hum  <= HUM_MODERATE_HIGH) {
    return MODERATE;
  }
  // Everything else is uncomfortable
  return UNCOMFORTABLE;
}


// Turns on the correct LED and turns off the others.
void updateLEDs(ComfortLevel level) {
  turnOffAllLEDs();  // Start with a clean slate
  switch (level) {
    case COMFORTABLE:
      digitalWrite(GREEN_LED,  HIGH);   // Green ON
      break;
    case MODERATE:
      digitalWrite(YELLOW_LED, HIGH);   // Yellow ON
      break;
    case UNCOMFORTABLE:
      digitalWrite(RED_LED,    HIGH);   // Red ON
      break;
  }
}
// Helper — switches all three LEDs off.
void turnOffAllLEDs() {
  digitalWrite(GREEN_LED,  LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED,    LOW);
}
// Rapidly blinks the Red LED 3 times to indicate a sensor read error.
void blinkErrorLED() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(RED_LED, HIGH);
    delay(150);
    digitalWrite(RED_LED, LOW);
    delay(150);
  }
}
// Outputs sensor data and comfort status to Serial Monitor.
void printReadings(float temp, float hum, ComfortLevel level) {
  // Separator line
  Serial.println(F("────────────────────────────────────────"));
  // Temperature
  Serial.print(F("Temperature : "));
  Serial.print(temp, 1);
  Serial.println(F(" °C"));
  // Humidity
  Serial.print(F("Humidity    : "));
  Serial.print(hum, 1);
  Serial.println(F(" %"));

  // Comfort status
  Serial.print(F("Status      : "));
  switch (level) {
    case COMFORTABLE:
      Serial.println(F("COMFORTABLE  (Green LED ON)"));
      break;
    case MODERATE:
      Serial.println(F("MODERATE     (Yellow LED ON)"));
      break;
    case UNCOMFORTABLE:
      Serial.println(F("UNCOMFORTABLE (Red LED ON)"));
      break;
  }
  Serial.println();
}
