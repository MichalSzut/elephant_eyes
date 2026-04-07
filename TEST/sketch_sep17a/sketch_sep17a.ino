#include <Servo.h>

// Obiekty serw
Servo servoX;
Servo servoY;

// prędkość obrotu
const int speedY = 4;  // 4x szybciej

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
  targetY = map(yval, 0, 1023, 5, 175);

  // Ograniczenia
  targetX = constrain(targetX, 0, 180);
  targetY = constrain(targetY, 0, 180);

  // Jeżeli serwa są podpięte – krokowo zmieniamy pozycję
  if (servosAttached) {
    // X – normalna prędkość
    if (currentX < targetX) currentX++;
    else if (currentX > targetX) currentX--;

  if (currentY < targetY) currentY += speedY;
    else if (currentY > targetY) currentY -= speedY;

  if (abs(currentY - targetY) < speedY) currentY = targetY;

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