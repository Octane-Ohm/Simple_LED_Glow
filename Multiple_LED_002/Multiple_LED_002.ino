const int LED_1 = 4;
  const int LED_2 = 6;
  const int LED_3 = 7;
  const int BUTTON_PIN = 5;

  // Independent timing travels
  const unsigned long fastInterval = 500;
  const unsigned long fadeInterval = 30;
  const unsigned long slowInterval = 2000;

  // Independet timers
  unsigned long fastPrevious = 0;
  unsigned long fadePrevious = 0;
  unsigned long slowPrevious = 0;

  // LED States
  bool fastState = false;
  bool slowState = false;

  // PWM state
  int brightness = 0;
  int fadeAmount = 5;
  
  //Switch state
  int previousButtonState = -1;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  pinMode(LED_1, OUTPUT);
  pinMode(LED_3, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(LED_1, LOW);
  digitalWrite(LED_3, LOW);

  // Configure PWM for LED 2
  if (!ledcAttach(LED_2, 5000, 8)) {
    Serial.println("PWM initialization failed");

    while (true) {
      delay(1000);
    }
  }
  ledcWrite(LED_2, 0);

  Serial.println("Octane & Ohm - Experiment 09");
  Serial.println("Independent LED Operations");
  Serial.println("System Ready");
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long now = millis();
  int buttonState = digitalRead(BUTTON_PIN);

  // Master switch control
  if (buttonState != previousButtonState) {
    if (buttonState == LOW) {
      fastPrevious = now;
      fadePrevious = now;
      slowPrevious = now;

      Serial.println("Switch ON - All tasks started");
    } else {
      fastState = false;
      slowState = false;
      
      brightness = 0;
      fadeAmount = 5;

      digitalWrite(LED_1, LOW);
      ledcWrite(LED_2, 0);
      digitalWrite(LED_3, LOW);

      Serial.println("Switch OFF - All tasks stopped");
    }

    previousButtonState = buttonState;
  }

  // Do nothing when Switch is OFF
  if (buttonState == HIGH) {
    return;
  }

  // TASK 1: Fast blinking LED
  if (now - fastPrevious >= fastInterval) {
    fastPrevious = now;

    fastState = !fastState;

    digitalWrite(LED_1, fastState);
  }

  // TASK 2: PWM breathing LED
  if (now - fadePrevious >= fadeInterval) {
    fadePrevious = now;
    brightness += fadeAmount;

    if (brightness >= 255) {
      brightness = 255;
      fadeAmount = -5;
    }

    if (brightness <= 0) {
      brightness = 0;
      fadeAmount = 5;
    }

    ledcWrite(LED_2, brightness);
  }

  // TASK 3: Slow blinking LED
  if (now - slowPrevious >= slowInterval) {
    slowPrevious = now;

    slowState = !slowState;

    digitalWrite(LED_3, slowState); 
  }

}
