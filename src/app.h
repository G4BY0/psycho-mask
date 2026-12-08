#pragma once
#include "battery.h"
#include "eyes.h"
#include "mist.h"

// Estado global compartido entre el loop principal y el servidor web.
extern Eyes eyes;
extern Mist mist;
extern Battery battery;
extern uint32_t rageCount;

void triggerRage(uint32_t ms);
void markDirty();     // pide guardar la configuración (con debounce)
void requestReboot();
