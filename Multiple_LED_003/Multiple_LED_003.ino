const int LED_PINS[] = {4, 6, 7};
const int LED_COUNT = 3;
const int BUTTON_PIN = 5;

// Animation settings
const unsigned long interval = 250;
unsigned long previousMillis = 0;

// Sequence state
int currentLED = 0;
int direction = 1;

// Switch state
int previousButtonState = -1;

void turnOffAllLEDs() {
  for (int i =0; i < LED_COUNT; i++) {
    digitalWrite(LED_PINS[i], LOW);
  }
}

void setup() {
  // put your setup code here, to run once:

  Serial.begin(115200);

  for(int i=0; i < LED_COUNT; i++) {
    pinMode(LED_PINS[i], OUTPUT);
  }
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  turnOffAllLEDs();

  Serial.println("Octane & Ohm - Experiment 10");
  Serial.println("Knight Rider LED Effect");
  Serial.println("System Ready");
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long now = millis();
  int buttonState = digitalRead(BUTTON_PIN);

  // Master Switch Control
  if (buttonState != previousButtonState) {
    turnOffAllLEDs();

    if (buttonState == LOW) {
      currentLED = 0;
      direction = 1;
      previousMillis = now;

      digitalWrite(LED_PINS[currentLED], HIGH);

      Serial.println("Switch ON - Animation Started");
    } else {
      Serial.println("Switch OFF - Animation Stopped");
    }
    previousButtonState = buttonState;
  }

  if (buttonState == HIGH) {
    return;
  }

  // Non-blocking LED sequence
  if (now - previousMillis >= interval) {
    previousMillis = now;

    turnOffAllLEDs();

    currentLED += direction;

    // Reverse direction at either end
    if (currentLED == LED_COUNT - 1) {
      direction = -1;
    } else if (currentLED == 0) {
      direction = 1;
    }

    digitalWrite(LED_PINS[currentLED], HIGH);
  }
}
