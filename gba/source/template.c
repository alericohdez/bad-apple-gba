#include <gba_video.h>
#include <gba_interrupt.h>
#include <gba_systemcalls.h>
#include <gba_dma.h>
#include <gba_sound.h>
#include <gba_timers.h>
#include "bad_apple_audio_bin.h"
#include "bad_apple_bin.h"

int main(void) {
	*(vu16*) 0x04000204 = 0x4317;
	irqInit();
	irqEnable(IRQ_VBLANK);

	int totalFrames = bad_apple_bin_size / 4800;
	int frameActual = 0;
	SetMode(MODE_4 | BG2_ENABLE);

	vu16* paleta = (vu16*) 0x05000000;
	paleta[0] = RGB5(0, 0, 0);
	paleta[1] = RGB5(31, 31, 31);
	vu32* vram = (vu32*) 0x0600A000;

	u32 lut[256][2];
	for(int b = 0; b<256; b++){
		lut[b][0]=((u32)((b >> 0) & 1) << 0) | ((u32)((b >> 1) & 1) << 8) | ((u32)((b >> 2) & 1) << 16) | ((u32)((b >> 3) & 1) << 24);
		lut[b][1]=((u32)((b >> 4) & 1) << 0) | ((u32)((b >> 5) & 1) << 8) | ((u32)((b >> 6) & 1) << 16) | ((u32)((b >> 7) & 1) << 24);
	}

	REG_SOUNDCNT_X = 0x0080;
	REG_SOUNDCNT_H = 0x0B04;

	REG_DMA1SAD = (u32) bad_apple_audio_bin;

	REG_DMA1DAD = (u32) 0x040000A0;

	REG_DMA1CNT = DMA_DST_FIXED | DMA_REPEAT | DMA32 | DMA_SPECIAL | DMA_ENABLE;

	REG_TM0CNT_L = -924;

	REG_TM0CNT_H = TIMER_START;

		while (1) {
			int posVram=0;
			for(int i = 0; i<4800; i++){
				u8 actual = bad_apple_bin[(frameActual * 4800) + i];
				vram[posVram++] = lut[actual][0];
				vram[posVram++] = lut[actual][1];
					
				
			}
			for(int v = 0; v<3; v++){
				VBlankIntrWait();
			}

			REG_DISPCNT^=BACKBUFFER;
			frameActual++;

			if(frameActual >= totalFrames){
				frameActual = 0;
				REG_DMA1CNT = 0;
				REG_DMA1SAD = (u32) bad_apple_audio_bin;
				REG_DMA1CNT = DMA_DST_FIXED | DMA_REPEAT | DMA32 | DMA_SPECIAL | DMA_ENABLE;
			}
			
			if(vram == (vu32*) 0x0600A000){
				vram = (vu32*) 0x06000000;
			}else{
				vram = (vu32*) 0x0600A000;
			}
			
			
		}
	
}