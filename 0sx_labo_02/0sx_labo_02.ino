int buttom = 2;
int ledPins[] = { 8, 9, 10, 11 };
const int minPtm = 0;
const int maxPtm = 1023;
const int minChPtm = 0;
const int maxChPtm = 20;
const int minPctPtm = 0;
const int maxPctPtm = 100;
int valuePctPtm = 0;
int valueChPtm = 0;
int indexLevel = 0;
unsigned long currentTime = 0;
const int potentiometre = A1;
int valueButtom;
int valuePtm = 0;
const int interval = 100;
int minIndex = 0;
int maxIndex = 4;
void onLight() {
  for (int i = 0; i < sizeof(ledPins); i++) {
    if (i <= indexLevel) {
      digitalWrite(ledPins[i], HIGH);
    } else {
      digitalWrite(ledPins[i], LOW);
    }
  }
}
int checkClic(unsigned long ct) {
  static unsigned long lastTime = 0;
  static int lastState = HIGH;
  const int rate = 50;
  int clic = 0;
  if (ct - lastTime < rate) {
    return clic;
  }
  lastTime = ct;
  int state = digitalRead(buttom);
  if (state == LOW) {
    if (lastState == HIGH) {
      clic = 1;
    }
  }
  lastState = state;
  return clic;
}
void displayProgress(int checkButtom) {
  if (checkButtom) {
    Serial.print("[");
    for (int i = 0; i < valueChPtm; i++) {
      Serial.print("*");
    }
    for (int i = 0; i < (maxChPtm - valueChPtm); i++) {
      Serial.print(".");
    }
    Serial.print("] ");
    Serial.print(valuePctPtm);
    Serial.println("%");
  }
}
void setup() {
  Serial.begin(9600);
  for (int i = 0; i < sizeof(ledPins); i++) {
    pinMode(ledPins[i], OUTPUT);
  }
  pinMode(buttom, INPUT_PULLUP);
}
void loop() {
  currentTime = millis();
  static unsigned long previousTime = 0;
  if (currentTime - previousTime >= interval) {
    previousTime = currentTime;
    valuePtm = analogRead(potentiometre);
    valuePctPtm = map(valuePtm, minPtm, maxPtm, minPctPtm, maxPctPtm);
    valueChPtm = map(valuePtm, minPtm, maxPtm, minChPtm, maxChPtm);
    indexLevel = map(valuePtm, minPtm, maxPtm, minIndex, maxIndex);
    onLight();
    int stateButtom = checkClic(currentTime);
    displayProgress(stateButtom);
  }
}
