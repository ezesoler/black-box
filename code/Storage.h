#ifndef STORAGE_H
#define STORAGE_H

#include <Arduino.h>
#include <EEPROM.h>

struct StorageData {
  uint32_t sequence;
  uint32_t kilometros; // Cambiado a uint32_t para soportar hasta 40000 km y
                       // evitar overflow
  uint16_t vueltas;
  uint16_t checksum;
};

class Storage {
public:
  void begin();
  void saveProgress(uint32_t km, uint16_t laps);
  void loadProgress(uint32_t &km, uint16_t &laps);
  void reset(); // Para debug o reset manual

private:
  static const int EEPROM_SIZE = 1024; // ATmega328P standard EEPROM size
  static const int DATA_SIZE = sizeof(StorageData);
  static const int MAX_SLOTS = EEPROM_SIZE / DATA_SIZE;

  int currentSlot;
  uint32_t currentSequence;

  uint16_t calculateChecksum(const StorageData &data);
};

#endif
