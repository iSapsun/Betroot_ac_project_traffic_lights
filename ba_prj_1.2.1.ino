#define LED_RED    4
#define LED_YELLOW 5
#define LED_GREEN  6

#define BUTTON_PIN 7

#define LDR_PIN 1

enum State {
  IDLE,
  RED,
  RED_YELLOW,
  GREEN,
  YELLOW
};

State currentState = IDLE;

unsigned long stateTime = 0;

const int T_RED = 3000;
const int T_RED_YELLOW = 1500;
const int T_GREEN = 3000;
const int T_YELLOW = 1500;

bool lastButton = LOW;

bool isPressed() {
  bool current = digitalRead(BUTTON_PIN);

  if (current == HIGH && lastButton == LOW) {
    delay(20);
    lastButton = current;
    return true;
  }

  lastButton = current;
  return false;
}

int getBrightness() {
  int val = analogRead(LDR_PIN);
  int brightness = map(val, 0, 4095, 255, 30);
  return constrain(brightness, 30, 255);
}

void setLights(bool r, bool y, bool g, int b) {
  analogWrite(LED_RED,    r ? b : 0);
  analogWrite(LED_YELLOW, y ? b : 0);
  analogWrite(LED_GREEN,  g ? b : 0);
}

void changeState(State s) {
  currentState = s;
  stateTime = millis();

  switch (currentState) {
    case RED:
      Serial.println("Рух заборонено");
      break;

    case RED_YELLOW:
      Serial.println("Увага");
      break;

    case GREEN:
      Serial.println("Рух дозволено");
      break;

    case YELLOW:
      Serial.println("Увага");
      break;

    case IDLE:
      Serial.println("Запусти світлофор знову");
      break;
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  pinMode(BUTTON_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);

  Serial.println("Готово. Натисни кнопку.");
}

void loop() {
  int brightness = getBrightness();

  switch (currentState) {

    case IDLE:
      setLights(0, 0, 0, 0);

      if (isPressed()) {
        Serial.println("Світлофор запущено");
        changeState(RED);
      }
      break;

    case RED:
      setLights(1, 0, 0, brightness);

      if (millis() - stateTime > T_RED) {
        changeState(RED_YELLOW);
      }
      break;

    case RED_YELLOW:
      setLights(1, 1, 0, brightness);

      if (millis() - stateTime > T_RED_YELLOW) {
        changeState(GREEN);
      }
      break;

    case GREEN:
      setLights(0, 0, 1, brightness);

      if (millis() - stateTime > T_GREEN) {
        changeState(YELLOW);
      }
      break;

    case YELLOW:
      setLights(0, 1, 0, brightness);

      if (millis() - stateTime > T_YELLOW) {
        changeState(IDLE);
      }
      break;
  }
}