// SPDX-License-Identifier: Zlib
// SPDX-FileNotice: Modified from the original version by the BlocksDS project.
//
// Copyright (C) 2005 Michael Noland (joat)
// Copyright (C) 2005 Jason Rogers (Dovoto)
// Copyright (C) 2005-2015 Dave Murphy (WinterMute)
// Copyright (C) 2023 Antonio Niño Díaz

// Default ARM7 core

#include <nds.h>
#include "NeoSystem7.h"
#include "NeoCpuZ80.h"
#include "NeoYM2610.h"
#include "NeoIPC.h"
#include "NeoAudio.h"

volatile bool exit_loop = false;

void power_button_callback(void)
{
    exit_loop = true;
}

void vblank_handler(void)
{
    inputGetAndSend();
}

int main(int argc, char *argv[])
{
	//Reset the clock if needed
	rtcReset();

    // Initialize sound hardware
    enableSound();

    // Read user information from the firmware (name, birthday, etc)
    readUserSettings();

    // Stop LED blinking
    ledBlink(0);

    // Using the calibration values read from the firmware with
    // readUserSettings(), calculate some internal values to convert raw
    // coordinates into screen coordinates.
    touchInit();

    irqInit();
    irqSet(IRQ_VBLANK, vblank_handler);
	SetYtrigger(0);
	irqSet(IRQ_TIMER3, neoAudioEventHandler);

    fifoInit();

    installSystemFIFO(); // Sleep mode, storage, firmware...

    // This sets a callback that is called when the power button in a DSi
    // console is pressed. It has no effect in a DS.
    setPowerButtonCB(power_button_callback);

    // NeoAudio owns timer 3. Keep SDK FIFO interrupts alive for DSi SD.
    irqEnable(IRQ_VBLANK | IRQ_VCOUNT | IRQ_TIMER3);
    REG_IME = 1;
    neoIPCInit();
    neoIPCWaitCommand(NEOARM7_RESET);

    neoSystem7Init();
    neoSystem7Reset();
	neoIPCAckCommand();
	neoSystem7Execute();

    return 0;
}