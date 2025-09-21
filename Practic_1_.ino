#include <Servo.h>

const int buttonPin = 2;
const int greenLedPin = 4;
const int redLedPin = 5;
const int servoPin = 10;

Servo myServo;

int buttonState = 0;
int lastButtonState = 0;
bool isServoRotated = false;

void setup() {
  pinMode(greenLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  
  pinMode(buttonPin, INPUT_PULLUP);
  
  myServo.attach(servoPin);

  digitalWrite(redLedPin, HIGH);
  digitalWrite(greenLedPin, LOW);
  myServo.write(0);
}

void loop() {
  buttonState = digitalRead(buttonPin);

  // Проверка нажатия кнопки
  if (buttonState == LOW && lastButtonState == HIGH) {
    // Задержка для устранения дребезга контактов
    delay(100);
    
    // Проверка состояния кнопки после задержки
    if (digitalRead(buttonPin) == LOW) {
      // Выключение красного светодиода
      digitalWrite(redLedPin, LOW);
      
      // Включение зеленого светодиода
      digitalWrite(greenLedPin, HIGH);
      
      // Поворот сервомотора на 90 градусов
      myServo.write(90);
      isServoRotated = true;
      
      delay(500);
    }
  }
  
  // Если кнопка отпущена и сервомотор был повернут
  if (buttonState == HIGH && lastButtonState == LOW && isServoRotated) {
    // Возвращение сервомотора в исходное положение
    delay(100);
    myServo.write(0);
    
    // Возвращение светодиодов в исходное состояние
    digitalWrite(greenLedPin, LOW);
    digitalWrite(redLedPin, HIGH);
    
    isServoRotated = false;
  }
  
  // Сохранение текущего состояния кнопки
  lastButtonState = buttonState;
}