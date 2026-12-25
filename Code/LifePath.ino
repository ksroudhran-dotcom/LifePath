
#include <ESP8266WiFi.h>
#include <FirebaseESP8266.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

#define FIREBASE_HOST "resqpath-533fc-default-rtdb.firebaseio.com"
#define FIREBASE_AUTH "YOUR_FIREBASE_DATABASE_SECRET"

#define DISTANCE_PATH "/KGA1SIGNAL/DISTANCE"

#define GREEN_RELAY D1
#define YELLOW_RELAY D2
#define RED_RELAY D3
#define BLUE_RELAY D4

#define RELAY_ACTIVE_LOW true

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

FirebaseData firebaseData;

const unsigned long FIREBASE_INTERVAL = 2000;
const unsigned long OLED_INTERVAL = 300;
const unsigned long BLUE_BLINK_INTERVAL = 500;
const unsigned long WIFI_RETRY_INTERVAL = 10000;

const unsigned long GREEN_DURATION = 30000;
const unsigned long YELLOW_DURATION = 5000;
const unsigned long RED_DURATION = 20000;

const int PRIORITY_DISTANCE = 500;
const int APPROACH_DISTANCE = 1000;

int ambulanceDistance = -1;

bool firebaseOnline = false;
bool distanceAvailable = false;
bool blueBlinkState = false;
bool displayReady = false;

unsigned long lastFirebaseRead = 0;
unsigned long lastOLEDUpdate = 0;
unsigned long lastBlueBlink = 0;
unsigned long lastSignalChange = 0;
unsigned long lastWiFiAttempt = 0;

enum SignalState {
  GREEN_STATE,
  YELLOW_AFTER_GREEN,
  RED_STATE,
  YELLOW_AFTER_RED
};

SignalState signalState = GREEN_STATE;

void setRelay(int pin, bool turnOn) {
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(pin, turnOn ? LOW : HIGH);
  } else {
    digitalWrite(pin, turnOn ? HIGH : LOW);
  }
}

void turnAllSignalsOff() {
  setRelay(GREEN_RELAY, false);
  setRelay(YELLOW_RELAY, false);
  setRelay(RED_RELAY, false);
  setRelay(BLUE_RELAY, false);
}

void setNormalSignal(SignalState state) {
  setRelay(GREEN_RELAY, state == GREEN_STATE);

  setRelay(
    YELLOW_RELAY,
    state == YELLOW_AFTER_GREEN ||
    state == YELLOW_AFTER_RED
  );

  setRelay(RED_RELAY, state == RED_STATE);
}

void initializeWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  lastWiFiAttempt = millis();
}

void maintainWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  if (millis() - lastWiFiAttempt >= WIFI_RETRY_INTERVAL) {
    lastWiFiAttempt = millis();
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  }
}

void initializeFirebase() {
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
  Firebase.reconnectWiFi(true);
}

void readFirebaseDistance() {
  if (WiFi.status() != WL_CONNECTED) {
    firebaseOnline = false;
    distanceAvailable = false;
    return;
  }

  if (Firebase.getInt(firebaseData, DISTANCE_PATH)) {
    int receivedDistance = firebaseData.intData();

    if (receivedDistance >= 0) {
      ambulanceDistance = receivedDistance;
      firebaseOnline = true;
      distanceAvailable = true;

      Serial.print("Ambulance Distance: ");
      Serial.println(ambulanceDistance);
    } else {
      firebaseOnline = false;
      distanceAvailable = false;
      Serial.println("Invalid distance received");
    }
  } else {
    firebaseOnline = false;
    distanceAvailable = false;

    Serial.print("Firebase Error: ");
    Serial.println(firebaseData.errorReason());
  }
}

void updateTrafficMode() {
  if (!distanceAvailable) {
    setNormalSignal(signalState);
    setRelay(BLUE_RELAY, false);
    blueBlinkState = false;
    return;
  }

  if (ambulanceDistance <= PRIORITY_DISTANCE) {
    setRelay(GREEN_RELAY, true);
    setRelay(YELLOW_RELAY, false);
    setRelay(RED_RELAY, false);
    setRelay(BLUE_RELAY, true);

    blueBlinkState = false;
    return;
  }

  if (ambulanceDistance < APPROACH_DISTANCE) {
    setNormalSignal(signalState);

    unsigned long currentMillis = millis();

    if (currentMillis - lastBlueBlink >= BLUE_BLINK_INTERVAL) {
      lastBlueBlink = currentMillis;
      blueBlinkState = !blueBlinkState;
    }

    setRelay(BLUE_RELAY, blueBlinkState);
    return;
  }

  setNormalSignal(signalState);
  setRelay(BLUE_RELAY, false);
  blueBlinkState = false;
}

void trafficSignalCycle() {
  unsigned long currentMillis = millis();

  switch (signalState) {
    case GREEN_STATE:
      if (currentMillis - lastSignalChange >= GREEN_DURATION) {
        signalState = YELLOW_AFTER_GREEN;
        lastSignalChange = currentMillis;
      }
      break;

    case YELLOW_AFTER_GREEN:
      if (currentMillis - lastSignalChange >= YELLOW_DURATION) {
        signalState = RED_STATE;
        lastSignalChange = currentMillis;
      }
      break;

    case RED_STATE:
      if (currentMillis - lastSignalChange >= RED_DURATION) {
        signalState = YELLOW_AFTER_RED;
        lastSignalChange = currentMillis;
      }
      break;

    case YELLOW_AFTER_RED:
      if (currentMillis - lastSignalChange >= YELLOW_DURATION) {
        signalState = GREEN_STATE;
        lastSignalChange = currentMillis;
      }
      break;
  }
}

void updateOLED() {
  if (!displayReady) {
    return;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("LIFEPATH SYSTEM");
  display.println("--------------------");

  display.setCursor(0, 20);
  display.print("Distance: ");

  if (distanceAvailable) {
    display.print(ambulanceDistance);
    display.println(" m");
  } else {
    display.println("Unavailable");
  }

  display.setCursor(0, 35);
  display.print("Mode: ");

  if (!distanceAvailable) {
    display.println("NO DATA");
  } else if (ambulanceDistance <= PRIORITY_DISTANCE) {
    display.println("PRIORITY");
  } else if (ambulanceDistance < APPROACH_DISTANCE) {
    display.println("APPROACHING");
  } else {
    display.println("NORMAL");
  }

  display.setCursor(0, 50);
  display.print("Firebase: ");
  display.println(firebaseOnline ? "ONLINE" : "OFFLINE");

  display.display();
}

void setup() {
  Serial.begin(115200);

  pinMode(GREEN_RELAY, OUTPUT);
  pinMode(YELLOW_RELAY, OUTPUT);
  pinMode(RED_RELAY, OUTPUT);
  pinMode(BLUE_RELAY, OUTPUT);

  turnAllSignalsOff();

  Wire.begin(D6, D5);

  displayReady = display.begin(
    SSD1306_SWITCHCAPVCC,
    OLED_ADDRESS
  );

  if (displayReady) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("LifePath Starting...");
    display.display();
  }

  initializeWiFi();
  initializeFirebase();

  signalState = GREEN_STATE;
  lastSignalChange = millis();

  lastFirebaseRead = millis();
  lastOLEDUpdate = millis();

  Serial.println("LifePath System Ready");
}

void loop() {
  unsigned long currentMillis = millis();

  maintainWiFi();

  if (currentMillis - lastFirebaseRead >= FIREBASE_INTERVAL) {
    lastFirebaseRead = currentMillis;
    readFirebaseDistance();
  }

  bool priorityMode =
    distanceAvailable &&
    ambulanceDistance >= 0 &&
    ambulanceDistance <= PRIORITY_DISTANCE;

  if (!priorityMode) {
    trafficSignalCycle();
  }

  updateTrafficMode();

  if (currentMillis - lastOLEDUpdate >= OLED_INTERVAL) {
    lastOLEDUpdate = currentMillis;
    updateOLED();
  }
}
