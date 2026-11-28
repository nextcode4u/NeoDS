#include "Default.h"
#include "LaunchPath.h"
#include "guiConsole.h"
#include "guiRender.h"
#include <unistd.h>
#include <nds/arm9/cache.h>
#include "EmuSystem.h"
#include "NeoSystem.h"
#include "NeoCpu.h"
#include "NeoVideo.h"
#include "NeoIPC.h"
#include "NeoAudioStream.h"
#include "guiBase.h"
#include "LayoutRomSelect.h"
#include "LayoutMain.h"

/*extern u16 __vram_lma[];
extern u16 __vram_start[];
extern u16 __vram_end[];

extern int VRAM_CODE vramCodeTest();

void neoCrt0()
{
	const u16* pSrc = __vram_lma;
	const u32 vramSize = (u32)__vram_end - (u32)__vram_start;
	u16* pDst = __vram_start;
	u32 i;

	powerON(POWER_ALL);
	vramSetBankE(VRAM_E_LCD);
	
	systemWriteLine("vramStart: %08X", (u32)__vram_start);
	systemWriteLine("vramLma: %08X", (u32)__vram_lma);
	systemWriteLine("vramEnd: %08X", (u32)__vram_end);
	systemWriteLine("vram size: %d", vramSize);

	for(i = 0; i < vramSize / 2; i++) {
		*pDst++ = *pSrc++;
	}

	systemWriteLine("Result: %d", vramCodeTest());

	for(i = 0; i < 60; i++) {
		swiWaitForVBlank();
	}
}*/

//extern u16 Z80DaaTable[];

int main(int argc, char* argv[])
{
	neoClearContext();
	DC_FlushAll();
	
	memset((void*)NEOIPC, 0, sizeof(TNeoIPC));
	//NEOIPC->arm7Ready = 0;
	//NEOIPC->arm9Ready = 0;
	NEOIPC->audioCommand = 0;
	NEOIPC->audioResult = 0;
	//NEOIPC->audioEnabled = 1;
	NEOIPC->globalAudioEnabled = 0;
	//NEOIPC->pZ80DaaTable = Z80DaaTable;

	neoIPCInit();

	guiSystemInit();

	bool initOk = systemInit();
	if(!initOk) {
		systemPanic("systemInit failed", 0);
		return 0;
	}

	//neoCrt0();

	char directory[1024];
	// The save format appends ".cfg" to this basename in a 256-byte buffer.
	char filename[252];
	bool requested = argc > 1 && argv && argv[1];
	bool launch = requested && neoLaunchPath(argv[1], directory, sizeof(directory),
											filename, sizeof(filename));
	if(launch && chdir(directory) != 0)
		launch = false;
	if(!launch) {
		// Standalone use remains available; arguments never require root ROMs.
		if(chdir("sd:/roms/Neo Geo") != 0) chdir("/");
		if(requested) guiConsoleLog("Could not open the requested .neo path");
	}
	neoSystemInit(".");

	guiFrameNew(TGuiLayoutMain);
	guiSystemProcess();
	g_neo->active = false;
	if(launch) {
		NEOIPC->globalAudioEnabled = 1;
		if(neoSystemOpen(filename)) {
			guiRenderClear();
			g_neo->active = true;
		}
		else NEOIPC->globalAudioEnabled = 0;
	}
	if(!g_neo->active) guiFramePush(TGuiLayoutRomSelect);
	neoSystemExecute();

	return 0;
}
