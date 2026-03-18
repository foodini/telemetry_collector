#include <Time.h>

#include "Sensor_GPS.h"
/*
#include "SAMDTimerInterrupt.h" //TODO(P2) ""-><>?
#include "SAMD_ISR_Timer.h"
*/

Adafruit_GPS* _adafruit_gps_for_timer_handler;

/*
void GPSReadTimerHandler(void) {
  _adafruit_gps_for_timer_handler->read();
}
*/

Sensor_GPS::Sensor_GPS(HardwareSerial* serial) :
  m_nmea_bytes(0)
{
  m_sensor = new Adafruit_GPS(serial);
  _adafruit_gps_for_timer_handler = m_sensor;
  //m_ITimer = new SAMDTimer(TIMER_TC3);

  /*
   * Getting from 9600 to 57600 baud is HARD. I've now done this on at least 6-8 different arduino
   * microcontrollers, and EVERY TIME there is something different about how the process goes. It's
   * a pain that a simple Serial.begin(new_rate) never works.
   */

  delay(1000); //Allow the GPS unit to come online and start responding to commands.

  // At 57600Hz, bytes will arrive _approximately_ every 125 usec.
  /*
  if(m_ITimer->attachInterruptInterval(125, GPSReadTimerHandler)) {
    Serial.println("Started GPS timer handler.");
  } else {
    while(true) {
      Serial.println("Cannot start GPS timer handler. (This is fatal and un-recoverable.)");
      delay(1000);
    }
  }
  */

  // On the TinyPICO, any pair of pins can be used as hardware serial pins.
  Serial.println("Begin (9600b) HardwareSerial...");

  m_sensor->begin(9600);
  m_sensor->sendCommand(PMTK_SET_BAUD_57600);
  delay(500);
  m_sensor->begin(57600);
  delay(500);

  Serial.println("Setting NEMA sentence format");
  //m_sensor->sendCommand(PMTK_SET_NMEA_OUTPUT_RMCONLY);
  //m_sensor->sendCommand(PMTK_SET_NMEA_OUTPUT_ALLDATA);
  //m_sensor->sendCommand(PMTK_SET_NMEA_OUTPUT_RMCGGA);  // Alt, but still too much data?
  //m_sensor->sendCommand(PMTK_SET_NMEA_OUTPUT_GGAONLY);   // Alt, but no date.
  delay(500);
  m_sensor->sendCommand("$PMTK314,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0*28"); // RMC and GGA (for alt)
  Serial.println("Switch to 10Hz");
  m_sensor->sendCommand(PMTK_SET_NMEA_UPDATE_10HZ);

  uint32_t start = millis();
  Serial.print("Waiting for GPS fix... ");
  unsigned long next_blink_time = 0;
  bool led_state = false;
  do {
    if (receive_and_parse()) {
      Serial.print("elapsed: ");
      Serial.print((millis() - start) / 1000.0);
      Serial.print(" fixquality:");
      Serial.print(m_sensor->fixquality);
      Serial.print(" fixquality_3d:");
      Serial.print(m_sensor->fixquality_3d);
      Serial.print(" sat:");
      Serial.print(m_sensor->satellites);
      Serial.print(" fix:");
      Serial.print(m_sensor->fix);
      Serial.print(" ");
      Serial.print(m_sensor->lastNMEA());
    }
  } while (!m_sensor->fix);
  Serial.println("Satellite fix found.");
}

bool Sensor_GPS::tick() {
  return(receive_and_parse());
}

unsigned long Sensor_GPS::epoch_time() {
  struct tm t;
  time_t epoch;

  t.tm_year = m_sensor->year + 100;
  t.tm_mon = m_sensor->month - 1;
  t.tm_mday = m_sensor->day;
  t.tm_hour = m_sensor->hour;
  t.tm_min = m_sensor->minute;
  t.tm_sec = m_sensor->seconds;

  epoch = mktime(&t);
  return ((unsigned long)epoch);
}

int Sensor_GPS::get_output_string(char* buf) {
  float decimal_latitude = degmins_to_decimal(m_sensor->latitude);
  float decimal_longitude = degmins_to_decimal(m_sensor->longitude);

  int bytes = snprintf(buf, get_output_buffer_size(),
    "%02d.%02d.%02d %02d:%02d:%02d.%03d %s%c %s%c %sm %sk %s° %sbGPS",
    m_sensor->year, m_sensor->month, m_sensor->day,
    m_sensor->hour, m_sensor->minute, m_sensor->seconds, m_sensor->milliseconds % 1000,
    String(decimal_latitude, 8).c_str(), m_sensor->lat,
    String(decimal_longitude, 8).c_str(), m_sensor->lon,
    String(m_sensor->altitude, 1).c_str(),
    String(m_sensor->speed, 1).c_str(),
    String(m_sensor->angle, 1).c_str(),
    String(m_nmea_bytes / (millis() / 10000.0), 1).c_str());  // Tends around 29,000. Ouch. Can we drive the line faster?

  return(bytes);
}

bool Sensor_GPS::receive_and_parse() {
  bool retval = false;
  while (m_sensor->read()) {
    if (m_sensor->newNMEAreceived()) {
      m_nmea_bytes += strlen(m_sensor->lastNMEA());
      //Serial.print(GPS->lastNMEA());
      //Serial.print('.');
      m_sensor->parse(m_sensor->lastNMEA());
      retval = true;
    }
  }
  return retval;
}

float Sensor_GPS::degmins_to_decimal(float degmins) {
  //Adafruit_GPS stores latitude and longitude in a format where everything to the left of
  //the decimal point is (degrees * 100) + minutes. Right of the decimal point is fraction
  //of minutes. We have to unpack this format to get an old-fashioned float. They probably
  //did it this way for the sake of getting the best precision out of a float that they
  //could.
  degmins /= 100.0;
  int degs = (int)degmins;
  float fract = degmins - degs;
  return degs + fract * 100.0 / 60.0;
}