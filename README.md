# Bad Apple!! — Game Boy Advance (Mode 4 + DMA Audio)

Full playback of **Bad Apple!!** on the **Game Boy Advance**, written from scratch in **C** (`devkitARM` / `libgba`) and **Java** without relying on external video engines or decoding libraries.

## Architecture & Technical Overview

The core challenge of playing an almost 4-minute video on a GBA is fitting both video and audio inside the physical **32 MB** limit of a standard cartridge while maintaining a steady **20 FPS** on a **16.78 MHz** ARM7TDMI CPU.

### 1. 1bpp Compression & Binary Packing (`converter/`)
* **Resolution & Format:** `240×160` pixels in **Mode 4** (8-bit indexed bitmap). Uncompressed, each frame would take `38,400 bytes` (`~168 MB` total).
* **1bpp Packing:** Taking advantage of the monochrome animation, the Java utility (`TilesBadApple.java`) packs **8 pixels per byte** (*LSB-first*, palette index `0` for black and index `1` for white).
* **Result:** Every frame is compressed down to **4,800 bytes**, fitting the entire video (~4,380 frames) into **~21 MB**.

### 2. Flicker-Free 20 FPS Rendering (`gba/`)
* **Double Buffering (*Page Flipping*):** While the display outputs one VRAM page, the CPU unpacks the next frame into the hidden page (`0x06000000` and `0x0600A000`), flipping the `BACKBUFFER` bit in `REG_DISPCNT` every **3 `VBlank` interrupts** (`60 Hz / 3 = 20 FPS`).
* **32-bit Lookup Table (*LUT*):** To eliminate real-time bit-shifting overhead and comply with the GBA's VRAM bus write constraints, a `u32 lut[256][2]` table is precomputed in IWRAM to translate each packed byte into two 32-bit writes (4 pixels per write).
* **ROM Speed Optimization:** `REG_WAITCNT = 0x4317` is configured on boot to reduce cartridge ROM waitstates and enable the prefetch buffer.

### 3. Hardware-Driven PCM Audio (Timers + DMA)
* **Exact Sample Rate:** Audio is encoded as **8-bit signed mono PCM (`s8`) at 18,157 Hz** (`~3.8 MB`). This frequency evenly divides the GBA system clock (`16,777,216 Hz / 924 = 18,157.16 Hz`), feeding **304 exact samples per `VBlank`** (912 per video frame) so audio and video never drift out of sync.
* **Zero CPU Overhead:** **Timer 0** (with a `-924` reload value) sets the sample rate and automatically triggers **DMA Channel 1**, streaming audio bytes from ROM straight into the *Direct Sound A* FIFO register (`0x040000A0`).

---

## Repository Structure

```text
gba-bad-apple/
├── converter/
│   └── src/tilesbadapple/TilesBadApple.java
├── gba/
│   ├── data/
│   ├── source/template.c
│   └── Makefile
└── .gitignore
