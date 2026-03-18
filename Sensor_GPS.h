#ifndef _SENSOR_GPS_H
#define _SENSOR_GPS_H

/*
 * IF YOU GET MULTIPLE DEFINITION ERRORS HERE, you'll need to follow the directions at:
 * https://github.com/khoih-prog/SAMD_TimerInterrupt#howto-fix-multiple-definitions-linker-error
 * ...under "HOWTO Fix Multiple Definitions Linker Error".
 * Bah
 */

#include <Adafruit_Sensor.h>  // not used in this demo but required!
#include <Adafruit_GPS.h>

#include "SensorInterface.h"

 // Whoever wrote SAMD_TimerInterrupt.h put function DEFINITIONS IN THEIR INCLUDE FILES, so I cannot
 // #include it, or any of it's library siblings in this .h file. They have to be sequestered in the
 // .cpp, so I'm forward declaring SAMDTimer here:
class SAMDTimerInterrupt;
typedef SAMDTimerInterrupt SAMDTimer;

class Sensor_GPS : public SensorInterface {
public:
  Sensor_GPS(HardwareSerial* serial);

  virtual int  get_output_buffer_size() final override { return 86; }
  virtual int  get_output_string(char* buf) final override;

  virtual bool tick() final override; // returns true if new data are available.

  unsigned long epoch_time();

  int milliseconds() { return m_sensor->milliseconds; }
  int seconds() { return m_sensor->seconds; }
  int minute() { return m_sensor->minute; }
  int hour() { return m_sensor->hour; }
  int day() { return m_sensor->day; }
  int month() { return m_sensor->month; }
  int year() { return m_sensor->year; }

private:
  bool           receive_and_parse();
  float          degmins_to_decimal(float degmins);

  Adafruit_GPS* m_sensor;
  SAMDTimer* m_ITimer;
  unsigned int   m_nmea_bytes;
};

#endif // _SENSOR_GPS_H