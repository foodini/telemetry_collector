#include "Sensor_LSM9DS1.h"

Sensor_LSM9DS1::Sensor_LSM9DS1()
{
  m_sensor = new Adafruit_LSM9DS1();

  for (int i = 0; i < 10; i++) {
    Serial.print("9-axis init: "); Serial.println(i); Serial.flush();
    delay(100);
  }
  while (!m_sensor->begin()) {
    Serial.println("Cannot initialize LSM9DS1 (accelerometer)"); Serial.flush();
    delay(500);
  }
  Serial.println("Found LSM9DS1 (accelerometer)"); Serial.flush();

  m_sensor->setupAccel(Adafruit_LSM9DS1::LSM9DS1_ACCELRANGE_4G);
  m_sensor->setupMag(Adafruit_LSM9DS1::LSM9DS1_MAGGAIN_4GAUSS);
  m_sensor->setupGyro(Adafruit_LSM9DS1::LSM9DS1_GYROSCALE_245DPS); //or 500DPS or 2000DPS
}

int Sensor_LSM9DS1::get_output_string(char* buf) {
  m_sensor->read();
  sensors_event_t a, m, g, temp;
  m_sensor->getEvent(&a, &m, &g, &temp);

  int retval = snprintf(buf, get_output_buffer_size(),
    "v<%s %s %s> r<%s %s %s>",
    String(a.acceleration.x).c_str(), String(a.acceleration.y).c_str(), String(a.acceleration.z).c_str(),
    String(g.gyro.x, 1).c_str(), String(g.gyro.y, 1).c_str(), String(g.gyro.z, 1).c_str());

  return retval;
}

bool Sensor_LSM9DS1::tick() {
  return false;
}