#ifndef INFRARED_H
#define INFRARED_H

#include <stdint.h>
#include <stdbool.h>
#include "IfxPort.h"
#include "IfxPort_PinMap.h"
#include "Bsp.h"

#define IR_PIN IfxPort_P33_0
#define HIGH 1
#define LOW 0

#define TICK_1US 100
#define MAX_PULSES 200
#define CAPTURE_TIME_TICKS 20000000

#define NEC_START_HIGH_TICKS (9000 * TICK_1US)
#define NEC_START_LOW_TICKS (4500 * TICK_1US)

#define NEC_BIT_MARK_TICKS (562 * TICK_1US)
#define NEC_ONE_SPACE_TICKS (1687 * TICK_1US)
#define NEC_ZERO_SPACE_TICKS (562 * TICK_1US)

#define NEC_TOLERANCE_TICKS (200 * TICK_1US)

typedef struct
{
    uint32_t state;
    uint32_t ticks;
} Pulse;

extern Pulse pulseBuffer[];
extern int pulseCount;

uint32_t getTicks(void);
void pulseIn(Pulse pulsebuffer[]);
uint32_t IR_decodeFrame(Pulse pulseBuffer[]);

#endif /* INFRARED_H */
