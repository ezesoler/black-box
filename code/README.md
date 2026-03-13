# 💻 Black Box — Código Arduino

Este directorio contiene el código fuente del proyecto **Black Box**, diseñado para ejecutarse en un **Arduino Nano** con una pantalla **OLED SH1106 de 128x64 píxeles**.

---

## 🔌 Componentes necesarios

| Componente | Especificación |
|------------|---------------|
| Microcontrolador | **Arduino Nano** (ATmega328P) |
| Pantalla | **OLED SH1106** 128x64px (I2C, dirección `0x3C`) |
| Alimentación | **Batería 18650** |
| Módulo de carga | **TP4056** |
| Interruptor | **Switch para teclado mecánico** (cualquier tipo) |
| Montaje Switch | **1 Hotswap para teclado mecánico** |
| Cableado | Cables Dupont / soldadura directa |

> [!NOTE]
> Es recomendable usar un booster para mantener los 5V estables, a pesar de que yo no lo usé y hasta ahora no tuve problemas.

### Esquema de conexiones

![Esquema de conexiones](../imgs/sketch_bb.png)

*Podés encontrar el archivo original del diagrama en **`Sketch.fzz`**.*

### Montaje del botón activador

Para detectar cuándo el celular está en la caja, el sistema usa un switch de teclado mecánico como botón físico. Para que sea más fácil de montar y conectar, se usó un **Hotswap** con los cables soldados. 

Sobre el switch va montada la pieza impresa "Trigger", que encastra directamente en la cruz del switch (como si fuera un keycap normal) y recibe el peso del celular.

![Montaje del botón Hotswap](../imgs/hotswap_key.png)

---

## 📁 Estructura de archivos

```
code/
├── main.ino        → Programa principal (setup, loop, animaciones)
├── Storage.h       → Definición de la clase Storage y estructura de datos
├── Storage.cpp     → Implementación del sistema de persistencia en EEPROM
└── Assets.h        → Sprites en formato bitmap (avión, nubes, íconos)
```

---

## 📄 Detalle de cada archivo

### `main.ino` — Programa principal

Es el archivo principal del sketch de Arduino. Contiene:

- **Configuración del hardware** — Inicialización de la pantalla OLED SH1106 vía I2C y del sistema de almacenamiento.
- **Sistema de juego** — Lógica de acumulación de kilómetros (425 km cada 30 minutos) y vueltas al mundo (cada 40.000 km).
- **Secuencia de arranque (`runStartupSequence`)** — Al encender, muestra las estadísticas acumuladas (vueltas al mundo + kilómetros) durante 3 segundos, seguido de un mensaje "BUEN VIAJE!" durante 2 segundos.
- **Animación (`drawScene`)** — Renderiza un avión estático en el centro con nubes animadas que se mueven a diferentes velocidades y alturas, creando un efecto de paralaje.
- **Interfaz (`drawUI`)** — Dibuja los contadores de kilómetros y vueltas al mundo en la parte superior de la pantalla.
- **Loop principal** — Ciclo continuo que actualiza contadores, dibuja la interfaz y la animación.

#### Constantes configurables

| Constante | Valor | Descripción |
|-----------|-------|-------------|
| `KM_UPDATE_INTERVAL` | `1800000` (30 min) | Intervalo de acumulación de km |
| `KM_PER_TICK` | `425` | Kilómetros sumados cada intervalo |
| `WORLD_LAP_KM` | `40000` | Km necesarios para una vuelta al mundo |
| `startupStatsDuration` | `3000` (3 seg) | Duración de la pantalla de estadísticas al inicio |
| `startupMsgDuration` | `2000` (2 seg) | Duración del mensaje "BUEN VIAJE!" |

---

### `Storage.h` / `Storage.cpp` — Persistencia en EEPROM

Sistema de almacenamiento que guarda el progreso en la **EEPROM** del ATmega328P (1024 bytes) con las siguientes características:

- **Wear Leveling** — Distribuye las escrituras en múltiples slots para extender la vida útil de la EEPROM (cada celda soporta ~100.000 ciclos de escritura).
- **Checksum** — Cada registro incluye un checksum para validar la integridad de los datos leídos.
- **Secuencia incremental** — Usa un número de secuencia para identificar siempre el dato más reciente.

#### Estructura de datos (`StorageData`)

```c
struct StorageData {
  uint32_t sequence;    // Número de secuencia (para encontrar el dato más reciente)
  uint32_t kilometros;  // Kilómetros acumulados (0 - 39999)
  uint16_t vueltas;     // Vueltas al mundo completadas
  uint16_t checksum;    // Checksum de integridad
};
```

#### Métodos principales

| Método | Descripción |
|--------|-------------|
| `begin()` | Escanea todos los slots de EEPROM y encuentra el dato válido más reciente |
| `loadProgress(km, laps)` | Carga los kilómetros y vueltas desde EEPROM |
| `saveProgress(km, laps)` | Guarda el progreso en el siguiente slot (round-robin) |
| `reset()` | Borra toda la EEPROM y reinicia los contadores |

---

### `Assets.h` — Sprites y gráficos

Contiene todos los bitmaps utilizados en la pantalla, almacenados en **PROGMEM** (memoria de programa) para no consumir RAM:

| Sprite | Tamaño | Uso |
|--------|--------|-----|
| `epd_bitmap_world_icon` | 15x15 px | Ícono de mundo pequeño (UI, esquina superior izquierda) |
| `epd_bitmap_world_icon_big` | 30x28 px | Ícono de mundo grande (pantalla de inicio) |
| `epd_bitmap_plane` | 84x34 px | Avión principal (animación central) |
| `epd_bitmap_cloud` | 35x17 px | Nube cercana (primer plano, movimiento rápido) |
| `epd_bitmap_nube_far` | 32x16 px | Nube lejana (fondo, movimiento lento) |

---

## 📚 Dependencias (Librerías Arduino)

| Librería | Uso |
|----------|-----|
| `Adafruit_GFX` | Motor gráfico base para pantallas |
| `Adafruit_SH110X` | Driver específico para la pantalla SH1106 |
| `Wire` | Comunicación I2C con la pantalla |
| `SPI` | Incluida por dependencia |
| `EEPROM` | Acceso a la memoria persistente del ATmega328P |

Podés instalar las librerías de Adafruit desde el **Library Manager** del Arduino IDE buscando `Adafruit GFX` y `Adafruit SH110X`.

---

## 🚀 Cómo cargar el código

1. Abrí el archivo `main.ino` con el **Arduino IDE**.
2. Seleccioná la placa **Arduino Nano** (procesador ATmega328P).
3. Instalá las librerías necesarias desde el Library Manager.
4. Conectá el Arduino Nano por USB.
5. Hacé clic en **Upload** (⬆️).

---

<p align="center">
  <a href="../README.md">⬅️ Volver al README principal</a>
</p>
