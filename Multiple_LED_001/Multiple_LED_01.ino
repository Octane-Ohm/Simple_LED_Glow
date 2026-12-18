const int LED_1 = 4;
const int LED_2 = 6;
const int LED_3 = 7;

const int BUTTON_PIN = 5;

int previousButtonState = -1;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  // Configure LED outputs
  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);
  pinMode(LED_3, OUTPUT);

  // Configure switch input
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Initially turn off all LEDs
  digitalWrite(LED_1, LOW);
  digitalWrite(LED_2, LOW);
  digitalWrite(LED_3, LOW);

  Serial.println("Octane & Ohm Experiment - 08");
  Serial.println("Multiple LED Control");
  Serial.println("System Ready");
}

void loop() {
  // put your main code here, to run repeatedly:
  int buttonState = digitalRead(BUTTON_PIN);

  if (buttonState != previousButtonState) {
    if (buttonState == LOW) {
      digitalWrite(LED_1, HIGH);
      digitalWrite(LED_2, HIGH);
      digitalWrite(LED_3, HIGH);

      Serial.println("Switch ON - All LEDs ON");
    } else {
      digitalWrite(LED_1, LOW);
      digitalWrite(LED_2, LOW);
      digitalWrite(LED_3, LOW);

      Serial.println("Switch OFF - All LEDs OFF");
    }
    previousButtonState = buttonState;
  }

  delay(50);
}
