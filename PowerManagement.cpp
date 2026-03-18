#include "PowerManagement.h"
#include "Arduino.h" // WHY THE HELL DO I NEED THIS HERE, BUT IN NO OTHER .cpp FILE IN THE PROJECT???


bool is_usb_connected() {
  return true;
  /* TODO(P0): Re-enable

  //I have a 10k&10k ohm voltage divider between 5v and gnd. It reads 4.85v when USB is connected
  //and 1.68v on battery. analogRead() tends to read around 752 when USB is plugged in.
  int voltage_10bit = analogRead(A6); // WHY CAN'T I REFER TO THIS AS A4???!!!
  Serial.print("Voltage divider reads: ");
  Serial.println(voltage_10bit);
  if(voltage_10bit > 500)
    return true;
  return false;
  */
}

// Flash memory is only good for about 10k writes before it stops accepting writes. To give myself
// a lot more breatheing room, I store an "address" in the first location and use the flash block
// at that address to cycle my boolean for a while. When that address overflows, I move on to the
// next address. This means that all 65 locations cycle at about the same rate and I should get
// up to 64*10,000 cycles before something goes wrong.
//
// One complication, flash memory is written in blocks. Updating any part of the block requires a
// rewrite of the entire block. So... I have to work with the 64-byte block size on the MKRZero.
// The address is an index (between 0 and 255) which is multiplied by 64 to get the offset of the
// block in flash memory.
#define EEPROM_PAGE_COUNT 20
#define EEPROM_NUM_COUNTERS (EEPROM_PAGE_COUNT-1)
bool get_new_boot_state() {
  //TODO(P0): deal with eeprom on the atmel. I should have made this a lib ages ago.

  /*
  if (!EEPROM.isValid()) {
    for(int i=0; i<EEPROM_PAGE_COUNT; i++) {
      EEPROM.write(i*64, 0);
    }
    EEPROM.commit();
  }

  int counter_offset = EEPROM.read((EEPROM_NUM_COUNTERS)*64);
  int counter_value = EEPROM.read(counter_offset*64);
  counter_value++;
  if(counter_value == EEPROM_NUM_COUNTERS) {
    counter_offset = (counter_offset + 1) % (EEPROM_NUM_COUNTERS);
    counter_value = 0;
    EEPROM.write((EEPROM_NUM_COUNTERS)*64, counter_offset);
  }
  EEPROM.write(64*counter_offset, counter_value);
  EEPROM.commit();

  return(counter_value&1?true:false);
  */
  return true;
}

// When the device is on battery, I only want it to power up every other time. This allows me to
// use the reset button as a power switch. Each time I power up, I make read the last state in
// EEPROM memory and, before booting to the opposite state, update memory to reflect this run's
// choice.
//
void power_up_or_not() {
  if (is_usb_connected())
    return;

  Serial.print("Checking boot state...");
  if (get_new_boot_state()) {
    Serial.println("  [Powering up.]");
    return;
  }

  // Turn off all the peripherals
  //digitalWrite(PERIPHERAL_POWER_CONTROL_PIN, LOW);

  Serial.println("  [Powering down.]");
  delay(1000);

  while (true)
    Serial.println("TODO(P0): Need powerdown solution.");
}