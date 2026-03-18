#ifndef _SENSOR_MS5611_H
#define _SENSOR_MS5611_H

#define MS5611_KALMAN true
#include "arduino_ms5611_spi.h"
#include "SensorInterface.h"

class Sensor_ms5611 : public SensorInterface {
public:
  Sensor_ms5611(bool proxied, unsigned long proxy_id = -1, bool sender = false,
    int csb_pin = -1, int miso_pin = -1, int mosi_pin = -1, int sck_pin = -1);

  virtual int  get_output_buffer_size() final override { return 16; }
  virtual int  get_output_string(char* buf) final override;

  virtual bool tick() final override; // returns true if new data are available.
  void tick(float temperature, float pressure); // Called, by the Radio, to set values of proxied objects.

private:
  bool m_proxied, m_sender;
  unsigned long m_proxy_id;

  MS5611_SPI* m_sensor;
  KalmanFilter* m_temp_filter;
  KalmanFilter* m_pressure_filter;
};

#endif // _SENSOR_MS5611_H