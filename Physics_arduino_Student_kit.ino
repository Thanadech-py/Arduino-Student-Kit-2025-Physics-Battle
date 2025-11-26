#include <Servo.h>

int sen1 = A0;
int sen2 = A3;

float timeFirst;
float timeScnd;
float timediff;
float speedConst = 1.40;   

float velocity = 0;

Servo angle;

float velocity_cal() {
  int s1 = analogRead(sen1);
  int s2 = analogRead(sen2);

  // วัตถุผ่านเซนเซอร์ 1 ก่อน
  if (s1 < 500 && s2 > 500) {
    timeFirst = millis();
  }

  // วัตถุผ่านเซนเซอร์ 2 ถัดมา
  if (s2 < 500 && s1 > 500) {
    timeScnd = millis();
    timediff = (timeScnd - timeFirst) / 1000.0; // ms → s

    if (timediff > 0) {
      velocity = speedConst / timediff;  // m/s
      Serial.print("Velocity = ");
      Serial.print(velocity);
      Serial.println(" m/s");
    }
  }
  return velocity;
}

int servo_change(int actual_degree) {
  int servoDeg = map(actual_degree, 0, 270, 0, 180);
  return servoDeg;
}

void Projectiles(float distance) {
  float g = 9.8;

  if (velocity <= 0) return;

  float val = (g * distance) / velocity * velocity;

  float theta = asin(val) * 180 / PI / 2;

  Serial.print("Projectile angle = ");
  Serial.println(theta);

  int servoDeg = servo_change(theta);
  angle.write(servoDeg);
}

void setup() {
  Serial.begin(9600);
  angle.attach(9);
}

void loop() {
  velocity_cal();          // 1) measure velocity
  Projectiles(1.0);        // 2) theta
}
