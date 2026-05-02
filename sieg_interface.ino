volatile int pwm_value = 0;
volatile int prev_time = 0;
volatile boolean updated = false;
unsigned long last_milis = 0;
boolean running = false;

const byte pwmInputPin = 2;
const byte stopPin = 12;
const byte startPin = 11;

void setup() {
    Serial.begin(115200);
    pinMode(stopPin, INPUT);
    pinMode(startPin, INPUT);
    digitalWrite(stopPin, HIGH);
    digitalWrite(startPin, HIGH);
    // when pin D2 goes high, call the rising function
    pinMode(pwmInputPin, INPUT_PULLUP);
    attachInterrupt(0, rising, RISING);
}

void loop() {
    if (updated) {
        if (!running) {
            running = true;
            startSpindle();
        }
        updated = false;

    } else {
        if (running) {
            stopSpindle();
            running = false;
        }
    }

    Serial.println(running);
    delay(100);
}

void stopSpindle() {
    Serial.println("stop spindle");
    pinMode(stopPin, OUTPUT);
    digitalWrite(stopPin, LOW);
    delay(1000);
    digitalWrite(stopPin, HIGH);
    pinMode(stopPin, INPUT);
}

void startSpindle() {
    Serial.println("start spindle");
    pinMode(startPin, OUTPUT);
    digitalWrite(startPin, LOW);
    delay(1000);
    digitalWrite(startPin, HIGH);
    pinMode(startPin, INPUT);
}

void rising() {
    attachInterrupt(digitalPinToInterrupt(pwmInputPin), falling, FALLING);
    prev_time = micros();
}

void falling() {
    attachInterrupt(digitalPinToInterrupt(pwmInputPin), rising, RISING);
    pwm_value = micros()-prev_time;
    updated = true;
    Serial.println(pwm_value);
}
