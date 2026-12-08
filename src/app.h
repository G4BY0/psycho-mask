#pragma once
#include "battery.h"
#include "eyes.h"
#include "mist.h"

// Global state shared between the main loop and the web server.
extern Eyes eyes;
extern Mist mist;
extern Battery battery;
extern uint32_t rageCount;

void triggerRage(uint32_t ms);
void markDirty();     // request a (debounced) settings save
void requestReboot();
