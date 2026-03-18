#ifndef _SENSOR_LSM9DS1_H
#define _SENSOR_LSM9DS1_H

#include <Adafruit_Sensor.h>  // not used in this demo but required!
#include <Adafruit_LSM9DS1.h>

#include "SensorInterface.h"

class Sensor_LSM9DS1 : public SensorInterface {
public:
  Sensor_LSM9DS1();

  virtual int  get_output_buffer_size() final override { return 42; }
  virtual int  get_output_string(char* buf) final override;

  virtual bool tick() final override; // returns true if new data are available.

private:
  Adafruit_LSM9DS1* m_sensor;
};

#endif // _SENSOR_LSM9DS1_H