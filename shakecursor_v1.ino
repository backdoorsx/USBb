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

void shake_cursor(int durationMs, int intensity, int delayMs) {
  unsigned long start = millis();

  while (millis() - start < durationMs) {
    int moveX = random(-intensity, intensity + 1);
    int moveY = random(-intensity, intensity + 1);

    Mouse.move(moveX, moveY);

    delay(delayMs);
  }
}

void left_click_hold(int holdTimeMs) {
  Mouse.press(MOUSE_LEFT);
  delay(holdTimeMs);
  Mouse.release(MOUSE_LEFT);
}

void jump_side(int distance) {
  float angle = random(0, 628) / 100.0; // 0.00 → 6.28

  int x = distance * cos(angle);
  int y = distance * sin(angle);

  while (x != 0 || y != 0) {
    int stepX = constrain(x, -127, 127);
    int stepY = constrain(y, -127, 127);

    Mouse.move(stepX, stepY);

    x -= stepX;
    y -= stepY;

    delay(1); // malé oneskorenie pre stabilitu
  }
}

unsigned long t1 = millis();

void loop() {
  left_click_hold(random(1, 1111));
  delay(1111);
  shake_cursor(random(11, 1111), random(1, 5), random(10, 50));
  delay((random(1, 5))*60000); // uprav rýchlosť

  if(millis()-t1 >= 3600000UL ){
    t1 = millis();
    jump_side(666);
  }
}