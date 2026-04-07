/*#include <Servo.h>

// Obiekty serw
Servo servoX; // oko - poziom
Servo servoY; // oko - pion

// Piny serw
const int pinServoX = 10;   
const int pinServoY = 11;  

// Joystick
const int pinJoyX = A0;
const int pinJoyY = A1;

// Zmienne odczytu
int xval, yval;

void setup() {
  Serial.begin(9600);

  servoX.attach(pinServoX);
  servoY.attach(pinServoY);

  Serial.println("Eye Mechanism Ready");
}

void loop() {
  // Odczyt joysticka
  xval = analogRead(pinJoyX);
  yval = analogRead(pinJoyY);

  // Mapowanie joysticka do pełnego zakresu serwa
  //int angleX = map(xval, 0, 1023, 0, 180);   // poziom
  int angleX = map(xval, 0, 1023, 115, 60); 
  int angleY = map(yval, 0, 1023, 0, 180);   // pion

  // Ograniczenia (żeby nigdy nie wyszło poza 0–180°)
  angleX = constrain(angleX, 0, 180);
  angleY = constrain(angleY, 0, 180);

  // Sterowanie serwami
  servoX.write(angleX);   
  servoY.write(angleY);   
   
  // Debug
  Serial.print("X: "); Serial.print(angleX);
  Serial.print(" | Y: "); Serial.println(angleY);

  delay(10);
}*/

#include <Servo.h>

// Obiekty serw
Servo servoX;
Servo servoY;

// Piny serw
const int pinServoX = 10;
const int pinServoY = 11;

// Joystick
const int pinJoyX = A0;
const int pinJoyY = A1;

// Zmienne
int xval, yval;
int targetX = 90, targetY = 90;
int currentX = 90, currentY = 90;   // pozycje „rzeczywiste” serwa
bool servosAttached = true;

unsigned long neutralStart = 0;

void setup() {
  Serial.begin(9600);
  servoX.attach(pinServoX);
  servoY.attach(pinServoY);
  Serial.println("Eye Mechanism Ready");
}

void loop() {
  // Odczyt joysticka
  xval = analogRead(pinJoyX);
  yval = analogRead(pinJoyY);

  // Mapowanie joysticka do zakresów
  targetX = map(xval, 0, 1023, 110, 70);
  targetY = map(yval, 0, 1023, 10, 170);

  // Ograniczenia
  targetX = constrain(targetX, 0, 180);
  targetY = constrain(targetY, 0, 180);

  // Jeżeli serwa są podpięte – krokowo zmieniamy pozycję
  if (servosAttached) {
    if (currentX < targetX) currentX++;
    else if (currentX > targetX) currentX--;

    if (currentY < targetY) currentY++;
    else if (currentY > targetY) currentY--;

    servoX.write(currentX);
    servoY.write(currentY);
  }

  // Sprawdzenie czy joystick w neutralu
  bool neutral = (abs(xval - 512) < 30) && (abs(yval - 512) < 30);

  if (neutral) {
    if (neutralStart == 0) neutralStart = millis();

    // Czy jesteśmy blisko celu?
    bool atTarget = (abs(currentX - targetX) < 2) && (abs(currentY - targetY) < 2);

    // Po 3 s neutralu + jeśli serwo doszło do celu → odłącz
    if (atTarget && (millis() - neutralStart > 3000) && servosAttached) {
      servoX.detach();
      servoY.detach();
      servosAttached = false;
      Serial.println("Serwa odłączone (neutral + na celu)");
    }
  } else {
    neutralStart = 0; // reset czasu neutralu
    if (!servosAttached) {
      // ponowne podłączenie
      servoX.attach(pinServoX);
      servoY.attach(pinServoY);
      servosAttached = true;
      Serial.println("Serwa ponownie podłączone");
    }
  }

  delay(10);
}