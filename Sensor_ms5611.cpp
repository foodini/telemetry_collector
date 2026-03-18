#include "Radio.h"
#include "Sensor_ms5611.h"

Sensor_ms5611::Sensor_ms5611(bool proxied, unsigned long proxy_id, bool sender,
  int csb_pin, int miso_pin, int mosi_pin, int sck_pin) :
  m_proxied(proxied),
  m_proxy_id(proxy_id),
  m_sender(sender)
{
  //TODO(P0): Should I have a kalman filter for altitude? I suspect that the "f(press, temp) -> alt" is less
  //          accurate when computed over filtered data, but the filter isn't cheap.
  bool sensor = true;
  bool filters = true;
  if (proxied) {
    if (sender) {
      filters = false;
    } else {
      sensor = false;
    }
  }

  if (sensor) {
    m_sensor = new MS5611_SPI(csb_pin, miso_pin, mosi_pin, sck_pin, 2);
  } else {
    m_sensor = NULL;
  }

  if (filters) {
    m_pressure_filter = new KalmanFilter(3.0, 1.5);
    m_temp_filter = new KalmanFilter(1.6, 0.8);
  } else {
    m_pressure_filter = NULL;
    m_temp_filter = NULL;
  }
}

bool Sensor_ms5611::tick() {
  if (m_proxied) {
    RadioMessage m;
    if (m_sender) {
      if (m_sensor->tick()) {
        m.altitude = m_sensor->get_altitude();
        m.pressure = m_sensor->get_pressure();
        m.temp = m_sensor->get_temperature();
        m.proxy_id = m_proxy_id;
        Radio::get_instance()->send(&m);
        delay((micros() % 3) + 1); // Just to try to keep the sensors from shouting too much - or syncing up.
      }
    } else {
      // This is the recipient. See if there's a message for us in the Radio.
      if (Radio::get_instance()->tick(&m, m_proxy_id)) {
        m_pressure_filter->tick(m.pressure);
        m_temp_filter->tick(m.temp);
        return true;
      }
    }
    return false;
  } else {
    bool result = m_sensor->tick();
    if (result) {
      m_pressure_filter->tick(m_sensor->get_pressure());
      m_temp_filter->tick(m_sensor->get_temperature());
      return true;
    }
  }
  return false;
}

void Sensor_ms5611::tick(float temperature, float pressure) {
  m_pressure_filter->tick(pressure);
  m_temp_filter->tick(temperature);
}

int Sensor_ms5611::get_output_string(char* buf) {
  float temp = m_temp_filter->get_estimate();
  float pressure = m_pressure_filter->get_estimate();
  float alt = MS5611_SPI::bar_and_temp_to_alt(pressure, temp);

  int bytes = snprintf(buf, get_output_buffer_size(), "%sC %sm", String(temp, 1).c_str(), String(alt, 1).c_str());

  m_pressure_filter->reset();
  m_temp_filter->reset();

  return bytes;
}