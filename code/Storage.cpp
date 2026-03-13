#include "Storage.h"

void Storage::begin() {
  currentSequence = 0;
  currentSlot = -1;
  uint32_t maxSeq = 0;

  // Buscar el slot con la secuencia más alta y checksum válido
  for (int i = 0; i < MAX_SLOTS; i++) {
    StorageData data;
    EEPROM.get(i * DATA_SIZE, data);

    if (calculateChecksum(data) == data.checksum) {
      if (data.sequence >= maxSeq) {
        maxSeq = data.sequence;
        currentSequence = maxSeq;
        currentSlot = i;
      }
    }
  }

  // Si no se encontró ningún dato válido, inicializar
  if (currentSlot == -1) {
    currentSlot = 0;
    currentSequence = 0;
    // No guardamos nada aún para no gastar ciclos innecesariamente al inicio si
    // está vacía
  }
}

void Storage::loadProgress(uint32_t &km, uint16_t &laps) {
  if (currentSlot == -1 || currentSequence == 0) {
    km = 0;
    laps = 0;
    return;
  }

  StorageData data;
  EEPROM.get(currentSlot * DATA_SIZE, data);

  if (calculateChecksum(data) == data.checksum) {
    km = data.kilometros;
    laps = data.vueltas;
  } else {
    // Fallback si falla la lectura (aunque ya validamos en begin)
    km = 0;
    laps = 0;
  }
}

void Storage::saveProgress(uint32_t km, uint16_t laps) {
  currentSequence++;
  currentSlot = (currentSlot + 1) % MAX_SLOTS;

  StorageData data;
  data.sequence = currentSequence;
  data.kilometros = km;
  data.vueltas = laps;
  data.checksum = calculateChecksum(data);

  EEPROM.put(currentSlot * DATA_SIZE, data);
}

void Storage::reset() {
  // Opcional: Borrar toda la EEPROM o invalidar slots
  for (int i = 0; i < EEPROM.length(); i++) {
    EEPROM.write(i, 0);
  }
  currentSequence = 0;
  currentSlot = 0;
}

uint16_t Storage::calculateChecksum(const StorageData &data) {
  uint16_t sum = 0;
  const uint8_t *p = (const uint8_t *)&data;
  // Checksum de los primeros bytes excluyendo el propio checksum (los últimos 2
  // bytes)
  for (size_t i = 0; i < sizeof(StorageData) - sizeof(data.checksum); i++) {
    sum += p[i];
  }
  return sum;
}
