#define PIN_X_PWR_IN PIN_PB0
#define PIN_Y1_PWR_IN PIN_PA1
#define PIN_Y2_PWR_IN PIN_PA2
#define PIN_Z_PWR_IN PIN_PA3

#define PIN_X_ALM_IN PIN_PB1
#define PIN_Y1_ALM_IN PIN_PB2
#define PIN_Y2_ALM_IN PIN_PB3
#define PIN_Z_ALM_IN PIN_PA7

#define PIN_LED PIN_PA4
#define PIN_OUT_PWR PIN_PA5
#define PIN_OUT_ALM PIN_PA6

int checkInterval = 1;
long led_millis = 0;
long led_interval = 200;
bool inAlarm = false;

void setup() {
  pinMode(PIN_X_PWR_IN, INPUT);
  pinMode(PIN_Y1_PWR_IN, INPUT);
  pinMode(PIN_Y2_PWR_IN, INPUT);
  pinMode(PIN_Z_PWR_IN, INPUT);

  pinMode(PIN_X_ALM_IN, INPUT);
  pinMode(PIN_Y1_ALM_IN, INPUT);
  pinMode(PIN_Y2_ALM_IN, INPUT);
  pinMode(PIN_Z_ALM_IN, INPUT);


  pinMode(PIN_OUT_PWR, OUTPUT);
  pinMode(PIN_OUT_ALM, OUTPUT);
  pinMode(PIN_LED, OUTPUT);

  digitalWrite(PIN_OUT_PWR, LOW);
  digitalWrite(PIN_OUT_ALM, LOW);
  delay(1000);
}

void ledBlink(){
  long m = millis();
  if(m - led_millis > led_interval) {
    led_millis = m; 
    switchLed();
  }
}

void switchLed(){
  if(digitalRead(PIN_LED)==HIGH)
    ledOff();
  else
    ledOn();
}

void ledOn(){
   digitalWrite(PIN_LED, HIGH); 
}

void ledOff(){
   digitalWrite(PIN_LED, LOW);
}

void checkState() {
 if(
    digitalRead(PIN_X_PWR_IN) == LOW ||
    digitalRead(PIN_Y1_PWR_IN) == LOW ||
    digitalRead(PIN_Y2_PWR_IN) == LOW ||
    digitalRead(PIN_Z_PWR_IN) == LOW){
      powerFailure();
  }else if(
    digitalRead(PIN_X_ALM_IN) == HIGH ||
    digitalRead(PIN_Y1_ALM_IN) == HIGH ||
    digitalRead(PIN_Y2_ALM_IN) == HIGH ||
    digitalRead(PIN_Z_ALM_IN) == HIGH){
      driverFailure();
  }else{
    resetPowerState();
    resetDriverState();
  }

}

void resetPowerState(){
  digitalWrite(PIN_OUT_PWR, LOW);
  ledOff();
}

void resetDriverState(){
  digitalWrite(PIN_OUT_ALM, LOW);
  ledOff();
}

void powerFailure(){
  digitalWrite(PIN_OUT_PWR, HIGH);
  ledBlink();
}

void driverFailure(){
 digitalWrite(PIN_OUT_ALM, HIGH);
  ledBlink();
}

void loop() {

   checkState();
}
