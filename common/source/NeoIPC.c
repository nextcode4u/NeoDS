#include <nds/ipc.h>
#include <nds/bios.h>
#include <nds/fifocommon.h>
#include <nds/interrupts.h>
#include "NeoIPC.h"

#ifdef ARM9

#include <stddef.h>
#include <nds/system.h>
#include "EmuSystem.h"
#include "NeoSystem.h"

volatile TNeoIPC* g_neoIPC;

STATIC_ASSERT(sizeof(TNeoIPC) <= 1024);
STATIC_ASSERT(offsetof(TNeoIPC, audioResult) == NEOIPC_AUDIORESULT - NEOIPC_ADDR);
STATIC_ASSERT(offsetof(TNeoIPC, audioCommandPending) == NEOIPC_AUDIOCOMMANDPENDING - NEOIPC_ADDR);

#else

#include "NeoSystem7.h"

#endif

#define NEOIPC_PACK_COMMAND(command, arg) \
	((command << NEOIPC_COMMAND_SHIFT) & NEOIPC_COMMAND_MASK) | \
	((arg << NEOIPC_ARG_SHIFT) & NEOIPC_ARG_MASK)

enum {
	IPCSTATE_IDLE,
	IPCSTATE_RECVD,
};

static u32 g_ipcState = IPCSTATE_IDLE;

static void neoIPCDelay()
{
	// Poll shared acknowledgements without a check/sleep lost-wakeup race.
	swiDelay(64);
}

void neoIPCInit()
{
#ifdef ARM9
	// ARM7 writes acknowledgements directly to RAM. Never cache this block.
	g_neoIPC = (volatile TNeoIPC*)memUncached((void*)NEOIPC_ADDR);
#endif
	// The SDK owns hardware FIFO framing, including DSi SD requests.
	// Its startup has already initialized FIFO on both processors.
}

u32 neoIPCSendCommandAsync(TNeoIPCCommand command)
{
	while(!fifoSendValue32(FIFO_USER_01, NEOIPC_PACK_COMMAND(command, 0)))
		neoIPCDelay();
	
#ifdef ARM9
	NEOIPC->arm9FifoSent++;
	//systemWriteLine("Sent command: %d (%d)", command, NEOIPC->arm9FifoSent);
	return NEOIPC->arm9FifoSent;
#else
	NEOIPC->arm7FifoSent++;
	return NEOIPC->arm7FifoSent;
#endif
}

void neoIPCSendCommand(TNeoIPCCommand command)
{
	const u32 message = neoIPCSendCommandAsync(command);
	neoIPCWaitCommandDone(message);
}


bool neoIPCCheckCommandDone(u32 message)
{
#ifdef ARM9
	const u32 processed = NEOIPC->arm7FifoProcessed;
#else
	const u32 processed = NEOIPC->arm9FifoProcessed;
#endif
	if(processed >= message) {
		return true;
	} else if(message - processed > 0x80000000) {
		// Assume wraparound if difference is large
		return true;
	} else {
		return false;
	}
}

void neoIPCWaitCommandDone(u32 message)
{
#ifdef ARM9
	//systemWriteLine("Waiting for index %d...", message);
#endif

	while(!neoIPCCheckCommandDone(message)) {
		neoIPCDelay();
#ifdef ARM9
		//systemWriteLine(" -> tick");
#endif
	}
#ifdef ARM9
	//systemWriteLine(" -> Done!");
#endif
}

u32 neoIPCRecvCommand()
{
	ASSERT(g_ipcState == IPCSTATE_IDLE);

	u32 command = 0;
	if(fifoCheckValue32(FIFO_USER_01)) {
		command = fifoGetValue32(FIFO_USER_01);
		g_ipcState = IPCSTATE_RECVD;
	}

	return command;
}

u32 neoIPCWaitCommand(TNeoIPCCommand command)
{
	u32 data = 0;

#ifdef ARM9
	systemWriteLine("Waiting for %d...", command);
#endif

	while(1) {
		data = neoIPCRecvCommand();
		if(NEOIPC_GET_COMMAND(data) == command) {
			break;
		} else if(data != 0) {
			//we got a valid command, but not the one we waiting for
			//just throw it away
#ifdef ARM9
			systemWriteLine(" -> Got %d...", data);
#endif
			neoIPCAckCommand();
		}
		neoIPCDelay();
	}

#ifdef ARM9
	systemWriteLine(" -> done!");
#endif

	return data;
}

void neoIPCAckCommand()
{
	ASSERT(g_ipcState == IPCSTATE_RECVD);
#ifdef ARM9
	NEOIPC->arm9FifoProcessed++;
#else
	NEOIPC->arm7FifoProcessed++;
#endif
	g_ipcState = IPCSTATE_IDLE;
}
