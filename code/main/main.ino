#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <SPI.h>
#include <Wire.h>

#include "Assets.h"
#include "Storage.h"

// --------------------
// Configuración OLED
// --------------------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --------------------
// Sistema de Archivos / Persistencia
// --------------------
Storage storage;

// --------------------
// Variables de Juego / Contadores
// --------------------
uint32_t kilometros = 0;
uint16_t vueltas = 0;

unsigned long lastKmUpdate = 0;
// 30 minutos = 1000ms * 60s * 30m = 1,800,000
const unsigned long KM_UPDATE_INTERVAL = 1800000;
const uint16_t KM_PER_TICK = 425;       // km sumados cada 30 min
const uint32_t WORLD_LAP_KM = 40000;

// --------------------
// Alternancia KM / Horas
// --------------------
// Duración de cada modo en ms
const unsigned long DISPLAY_KM_DURATION    = 5000; // 5s mostrando KM
const unsigned long DISPLAY_HOURS_DURATION = 3000; // 3s mostrando Horas
unsigned long lastDisplayToggle = 0;
bool showingHours = false;              // false = KM, true = Horas

// --------------------
// Variables de Animación (Nubes)
// --------------------
int xCloudFar = 140;
int yCloudFar = 5;
int speedCloudFar = 1;

int xCloudNear = 128;
int yCloudNear = 35;
int speedCloudNear = 3;

int xCloudNear2 = 128;
int yCloudNear2 = 35;
int speedCloudNear2 = 3;

// --------------------
// Setup
// --------------------
void setup() {
  Wire.begin();

  // Inicializar Pantalla
  if (!display.begin(OLED_ADDRESS, true)) {
    while (1)
      ; // Detener si falla la pantalla
  }

  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  // Inicializar Storage y Cargar datos
  storage.begin();
  storage.loadProgress(kilometros, vueltas);

  randomSeed(analogRead(0));

  runStartupSequence();
}

// --------------------
// Startup Logic
// --------------------
unsigned long startupStatsDuration = 3000;
unsigned long startupMsgDuration = 2000;

void runStartupSequence() {
  // --- FASE 1: Estadísticas (3s) ---
  display.clearDisplay();

  // Icono Mundo Grande (30x30) + Vueltas
  // Centrado verticalmente en la mitad superior o todo
  // Icono en X=30 (aprox), Texto en X=70 (aprox)

  int iconX = 35;
  int iconY = 10;
  display.drawBitmap(iconX, iconY, epd_bitmap_world_icon_big, 30, 28,
                     SH110X_WHITE);

  display.setTextSize(2);
  display.setCursor(iconX + 35, iconY + 8);
  display.print(vueltas);

  // Kilómetros abajo: "00000 KM"
  char buffer[10];

  // Re-check variable name: it's 'kilometros' (line 27)
  sprintf(buffer, "%05ld KM", kilometros);

  int16_t x1, y1;
  uint16_t w, h;
  display.setTextSize(1);
  display.getTextBounds(buffer, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, iconY + 35); // Centered below icon
  display.print(buffer);

  display.display();
  delay(startupStatsDuration);

  // --- FASE 2: Mensaje (2s) ---
  display.clearDisplay();
  display.setTextSize(1);
  const char *msg = "BUEN VIAJE!";
  display.getTextBounds(msg, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, (SCREEN_HEIGHT - h) / 2);
  display.print(msg);

  display.display();
  delay(startupMsgDuration);
}

// --------------------
// Update Logic (Contadores)
// --------------------
void updateCounters() {
  unsigned long currentMillis = millis();

  if (currentMillis - lastKmUpdate >= KM_UPDATE_INTERVAL) {
    lastKmUpdate = currentMillis;

    kilometros += KM_PER_TICK;
    bool dataChanged = true;

    // Chequear Vuelta al mundo
    if (kilometros >= WORLD_LAP_KM) {
      kilometros = kilometros % WORLD_LAP_KM; // Remanente
      vueltas++;
    }

    // Guardar solo cuando cambia (aunque aquí siempre cambia cada 30 min)
    if (dataChanged) {
      storage.saveProgress(kilometros, vueltas);
    }
  }
}

// --------------------
// Draw Helper Functions
// --------------------
void drawUI() {
  // --- Esquina Superior Izquierda: Icono Mundo + Vueltas ---
  display.drawBitmap(0, 0, epd_bitmap_world_icon, 15, 15, SH110X_WHITE);

  display.setTextSize(1);
  display.setCursor(18, 4); // Ajustado para alinear con el icono
  display.print(vueltas);

  // --- Esquina Superior Derecha: KM u Horas (alternando) ---
  // Actualizar estado de alternancia
  // KM se muestra 5s, Horas se muestra 3s
  unsigned long now = millis();
  unsigned long currentDuration = showingHours ? DISPLAY_HOURS_DURATION : DISPLAY_KM_DURATION;
  if (now - lastDisplayToggle >= currentDuration) {
    lastDisplayToggle = now;
    showingHours = !showingHours;
  }

  char buffer[12];
  if (showingHours) {
    // Calcular horas: cada KM_PER_TICK km = 0.5 hs
    // Total ticks acumulados en la vuelta actual
    uint32_t totalKm = (uint32_t)vueltas * WORLD_LAP_KM + kilometros;
    uint32_t ticks = totalKm / KM_PER_TICK;
    uint16_t horasEnteras = ticks / 2;
    bool medioHora = (ticks % 2) != 0;
    if (medioHora) {
      sprintf(buffer, "%u.5 HS", horasEnteras);
    } else {
      sprintf(buffer, "%u HS", horasEnteras);
    }
  } else {
    // Mostrar kilómetros: formato 00850 KM
    sprintf(buffer, "%05ld KM", kilometros);
  }

  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(buffer, 0, 0, &x1, &y1, &w, &h);

  display.setCursor(SCREEN_WIDTH - w - 2, 4);
  display.print(buffer);
}

void drawScene() {
  // ---- NUBE LEJANA (fondo) ----
  display.drawBitmap(xCloudFar, yCloudFar, epd_bitmap_nube_far, 29, 14,
                     SH110X_WHITE);
  xCloudFar -= speedCloudFar;
  if (xCloudFar < -35) {
    xCloudFar = 128 + random(20, 60);
    yCloudFar = random(0, 20);
    speedCloudFar = random(2, 3);
  }

  // ---- AVIÓN (medio) ----
  display.drawBitmap(22, 20, epd_bitmap_plane, 84, 34, SH110X_WHITE);

  // ---- NUBE CERCANA (primer plano) ----
  display.drawBitmap(xCloudNear, yCloudNear, epd_bitmap_cloud, 35, 17,
                     SH110X_WHITE);
  xCloudNear -= speedCloudNear;
  if (xCloudNear < -35) {
    xCloudNear = 128 + random(10, 40);
    yCloudNear = random(25, 47);
    speedCloudNear = random(3, 6);
  }

  display.drawBitmap(xCloudNear2, yCloudNear2, epd_bitmap_cloud, 35, 17,
                     SH110X_WHITE);
  xCloudNear2 -= speedCloudNear2;
  if (xCloudNear2 < -35) {
    xCloudNear2 = 128 + random(10, 40);
    yCloudNear2 = random(25, 47);
    speedCloudNear2 = random(3, 6);
  }
}

// --------------------
// Main Loop
// --------------------
void loop() {
  display.clearDisplay();

  updateCounters();
  drawUI();
  drawScene(); // Animación

  display.display();
}
