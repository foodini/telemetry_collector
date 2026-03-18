#ifndef _SENSORINTERFACE_H
#define _SENSORINTERFACE_H

class SensorInterface {
public:
  virtual int  get_output_buffer_size() = 0;
  virtual int  get_output_string(char* buf) = 0;

  virtual bool tick() = 0; // returns true if new data are available.
};

#endif // _SENSORINTERFACE_H