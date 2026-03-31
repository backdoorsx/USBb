#include <Mouse.h>

float angle = 0;
const float radius = 50;   // polomer (50 px = 100 px kruh)
const float step = 0.1;    // rýchlosť pohybu

int lastX = 0;
int lastY = 0;

void setup() {
  Mouse.begin();
  randomSeed(analogRead(0)); // lepšia náhodnosť
  delay(3300);
}

void drawCircle(int radius, float stepDelay) {
  float angle = 0;
  float step = 0.1;

  int lastX = 0;
  int lastY = 0;

  while (angle <= 2 * PI) {
    int x = radius * cos(angle);
    int y = radius * sin(angle);

    int moveX = x - lastX;
    int moveY = y - lastY;

    Mouse.move(moveX, moveY);

    lastX = x;
    lastY = y;

    angle += step;
    delay(stepDelay);
  }

  Mouse.move(-lastX, -lastY);
}

void shakeCursor(int durationMs, int intensity, int delayMs) {
  unsigned long start = millis();

  while (millis() - start < durationMs) {
    int moveX = random(-intensity, intensity + 1);
    int moveY = random(-intensity, intensity + 1);

    Mouse.move(moveX, moveY);

    delay(delayMs);
  }
}

void leftClickHold(int holdTimeMs) {
  Mouse.press(MOUSE_LEFT);
  delay(holdTimeMs);
  Mouse.release(MOUSE_LEFT);
}

void loop() {
  leftClickHold(random(1, 1111));
  delay(1111);
  shakeCursor(random(11, 1111), random(1, 5), random(10, 50));
  delay((random(1, 5))*60000); // uprav rýchlosť
}