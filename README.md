# Bad Apple!! — Game Boy Advance (Mode 4 + DMA Audio)

Reproducción completa de **Bad Apple!!** en **Game Boy Advance** escrita desde cero en **C** (`devkitARM` / `libgba`) y **Java**, sin depender de motores de vídeo ni librerías de decodificación externas.

## Arquitectura y funcionamiento técnico

El reto principal de reproducir un vídeo de casi 4 minutos en una GBA es encajar vídeo y audio dentro del límite físico de **32 MB** de un cartucho estándar manteniendo una tasa estable de **20 FPS** con una CPU ARM7TDMI a **16,78 MHz**.

### 1. Compresión 1bpp y empaquetado binario (`converter/`)
* **Resolución y formato:** `240×160` píxeles en **Mode 4** (bitmap indexado de 8 bits por píxel). Sin compresión, cada fotograma ocuparía `38.400 bytes` (`~168 MB` en total).
* **Empaquetado 1bpp:** Aprovechando que la animación es monocromática, la herramienta en Java (`TilesBadApple.java`) agrupa **8 píxeles en cada byte** (*LSB-first*, índice `0` para negro e índice `1` para blanco).
* **Resultado:** Cada fotograma se reduce a **4.800 bytes**, dejando el vídeo completo (~4.380 fotogramas) en **~21 MB**.

### 2. Renderizado a 20 FPS sin parpadeos (`gba/`)
* **Doble búfer (*Page Flipping*):** Mientras la pantalla muestra una página de VRAM, la CPU desempaqueta el siguiente fotograma en la página oculta (`0x06000000` y `0x0600A000`), alternando el bit `BACKBUFFER` de `REG_DISPCNT` cada **3 interrupciones `VBlank`** (`60 Hz / 3 = 20 FPS`).
* **Tabla de búsqueda (*LUT*) de 32 bits:** Para evitar calcular desplazamientos bit a bit en tiempo real y respetar las restricciones del bus de VRAM de la GBA, se precalcula en IWRAM una tabla `u32 lut[256][2]` que traduce cada byte empaquetado en dos escrituras de 32 bits (4 píxeles por escritura).
* **Aceleración de ROM:** Se configura `REG_WAITCNT = 0x4317` al inicio para reducir los ciclos de espera de lectura del cartucho y activar el *prefetch*.

### 3. Audio PCM por hardware (Timers + DMA)
* **Frecuencia exacta:** El audio está codificado en **PCM mono de 8 bits con signo (`s8`) a 18.157 Hz** (`~3,8 MB`). Esta frecuencia divide exactamente el reloj de la consola (`16.777.216 Hz / 924 = 18.157,16 Hz`), entregando **304 muestras exactas por `VBlank`** (912 por fotograma de vídeo) para evitar cualquier desfase.
* **Cero carga de CPU:** El **Timer 0** (con recarga `-924`) marca el ritmo de muestreo y dispara automáticamente el **Canal DMA 1**, que transfiere las muestras desde la ROM hacia el registro FIFO de *Direct Sound A* (`0x040000A0`).

---

## Estructura del repositorio

```text
gba-bad-apple/
├── converter/
│   └── src/tilesbadapple/TilesBadApple.java
├── gba/
│   ├── data/
│   ├── source/template.c
│   └── Makefile
└── .gitignore
