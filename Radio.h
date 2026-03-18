#ifndef _RADIO_H
#define _RADIO_H

#include <nRF24L01.h>
#include <RF24.h>

const int RADIO_CE_PIN = 9;
const int RADIO_CS_PIN = 10;
const int max_proxy_ids = 2;
// alt, pressure, temp will all be separated into unions when I need this struct for other datagrams.
typedef struct {
  float altitude;
  float pressure;
  float temp;
  unsigned long proxy_id; //Using a char here will cause the struct to be different sizes on different hardware.
} RadioMessage;

class Radio {
public:
  Radio(bool sender);
  void send(const RadioMessage* m);
  bool tick(RadioMessage* m, unsigned long proxy_id);
  static Radio* get_instance();

private:
  bool           m_sender;
  static Radio* c_the_instance;
  RF24* m_rf24;
  RadioMessage   m_messages[max_proxy_ids];
  bool           m_new_message[max_proxy_ids];

  void fail_check(long line);
  void debug_print(const RadioMessage* m, bool verbose);
};

#endif // _RADIO_H