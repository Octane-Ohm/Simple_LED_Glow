const int LED_PIN = 4;
const int BUTTON_PIN =5;

// PWM Configuration
const int PWM_FREQ = 5000;
const int PWM_RESOLUTION = 8;

// Brightness State
int brightness = 0;
int fadeAmount = 1;

// Switch State
int previousButtonState = -1;

// Non-blocking timing
unsigned long previousMillis = 0;
const unsigned long fadeInterval = 10;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Configure PWM on GPIO 4
  ledcAttach(LED_PIN, PWM_FREQ, PWM_RESOLUTION);
  ledcWrite(LED_PIN, 0);

  Serial.println("Octane & Ohm - Experiment 06");
  Serial.println("Switch controlled PWM LED Brightness Control");
}

void loop() {
  // put your main code here, to run repeatedly:

  int buttonState = digitalRead(BUTTON_PIN);
  unsigned long currentMillis = millis();

  // Detect Switch State Changes

  if (buttonState != previousButtonState) {
    if (buttonState == LOW) {
      Serial.println("Switch ON - Breathing effect started");
    } else {
      Serial.println("Switch OFF - LED turned off");

      brightness = 0;
      fadeAmount = 1;

      ledcWrite(LED_PIN, 0); 
    }

    previousButtonState = buttonState;
  }

  // Run PWM only when switch is ON

  if (buttonState == LOW) {
    if (currentMillis - previousMillis >= fadeInterval) {
      previousMillis = currentMillis;

      ledcWrite(LED_PIN, brightness);

      brightness += fadeAmount;

      // Reverse fade direction

      if (brightness >= 255) {
        brightness = 255;
        fadeAmount = -1;
      } else {
        brightness = 0;
        fadeAmount = 1;
      }
    }
  }
}
