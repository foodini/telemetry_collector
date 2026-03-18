#include "Radio.h"

Radio* Radio::c_the_instance = NULL;

Radio* Radio::get_instance() {
  while (c_the_instance == NULL) {
    Serial.println("get_instance() called on a NULL Radio pointer");
    delay(1000);
  }
  return c_the_instance;
}

Radio::Radio(bool sender) :
  m_sender(sender)
{
  while (c_the_instance != NULL) {
    Serial.println("You cannot configure multiple Radios on the same hardware (yet)");
    delay(1000);
  }
  c_the_instance = this;

  m_rf24 = new RF24(RADIO_CE_PIN, RADIO_CS_PIN, 500000);
  m_rf24->failureDetected = 0;
  fail_check(__LINE__);

  const byte address[6] = "00001";
  if (!m_rf24->begin()) {
    while (true) {
      Serial.println("Fatal failure initializing radio.");
      delay(1000);
    }
  }
  fail_check(__LINE__);
  m_rf24->setAddressWidth(5);
  m_rf24->setChannel(13);
  m_rf24->setDataRate(RF24_1MBPS);
  m_rf24->setAutoAck(false); //// maybe true?
  m_rf24->disableDynamicPayloads(); /// no idea
  m_rf24->disableAckPayload();
  m_rf24->setPayloadSize(sizeof(RadioMessage));
  m_rf24->setCRCLength(RF24_CRC_16);
  fail_check(__LINE__);

  if (m_sender) {
    Serial.println("Setting up new Radio as a sender");
    m_rf24->openWritingPipe(address);
    m_rf24->setPALevel(RF24_PA_MIN);
    m_rf24->stopListening();
  } else {
    Serial.println("Setting up new Radio as a receiver");
    m_rf24->openReadingPipe(0, address);
    m_rf24->setPALevel(RF24_PA_MIN);
    m_rf24->startListening();
  }
  fail_check(__LINE__);

  for (int i = 0; i < max_proxy_ids; i++) {
    m_new_message[i] = false;
  }
}

void Radio::fail_check(long line) {
  while (m_rf24->failureDetected) {
    Serial.print("RF24 failure detected at line ");
    Serial.println(line);
  }
}

void Radio::send(const RadioMessage* m) {
  while (m_sender != true) {
    Serial.println("You cannot send on a receive instance");
    delay(1000);
  }
  m_rf24->write(m, sizeof(RadioMessage));

  Serial.print("Sent: ");
  debug_print(m, false);
}

bool Radio::tick(RadioMessage* m, unsigned long proxy_id) {
  while (m_sender == true) {
    Serial.println("You cannot receive on a send instance");
    delay(1000);
  }

  while (m_rf24->available()) {
    RadioMessage tmp;
    m_rf24->read(&tmp, sizeof(RadioMessage));

    if (tmp.proxy_id >= max_proxy_ids) {
      Serial.print("BOGUS READ: ");
      debug_print(&tmp, true);
    } else {
      memcpy(&m_messages[tmp.proxy_id], &tmp, sizeof(RadioMessage));
      m_new_message[tmp.proxy_id] = true;
    }
  }

  bool retval = false;
  if (m_new_message[proxy_id]) {
    memcpy(m, &m_messages[proxy_id], sizeof(RadioMessage));
    m_new_message[proxy_id] = false;
    retval = true;
  }
  return retval;
}

void Radio::debug_print(const RadioMessage* m, bool verbose) {
  if (verbose) {
    unsigned char* char_ptr = (unsigned char*)m;
    for (int i = 0; i < sizeof(RadioMessage); i++) {
      for (unsigned char b = 0x80; b; b >>= 1) {
        Serial.print((char_ptr[i] & b) ? 1 : 0);
      }
      Serial.print(' ');
    }
  }
  Serial.print(m->altitude);
  Serial.print("m ");
  Serial.print(m->pressure);
  Serial.print("mbar ");
  Serial.print(m->temp);
  Serial.print("C ID:");
  Serial.print(m->proxy_id);
  Serial.print(" bytes:");
  Serial.println(sizeof(RadioMessage));
  Serial.flush();
}