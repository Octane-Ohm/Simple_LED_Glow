const int LED_PIN = 4;
const int BUTTON_PIN = 5;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(LED_PIN, LOW);

  Serial.println("Octane & Ohm - Button Control LED");
}

void loop() {
  // put your main code here, to run repeatedly:
  // int buttonState = digitalRead(BUTTON_PIN);

  // if(buttonState == LOW) {
  //   digitalWrite(LED_PIN, HIGH);
  //   Serial.println("Button Pressed - LED ON");
  // } else {
  //   digitalWrite(LED_PIN, LOW);
  //   Serial.println("Button Pressed - LED OFF");
  // }

  // delay(100);

  static int previousState = -1;

  int buttonState = digitalRead(BUTTON_PIN);
  if (buttonState != previousState) {
    if (buttonState == LOW) {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("Switch On - LED ON");
    } else {
      digitalWrite(LED_PIN, LOW);
      Serial.println("Switch On - LED OFF");
    }

    previousState = buttonState; 
  }
  
  delay(50);

}
