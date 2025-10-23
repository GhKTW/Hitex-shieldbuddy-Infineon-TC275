/*
    * infrared.c
    * NEC protocol timing constants in ticks (assuming 1 tick = 1 microsecond)
    * Adjust these values based on your timer configuration
    * For example, if your timer runs at 1 MHz, 1 tick = 1 microsecond
    * If your timer runs at 10 MHz, 1 tick = 0.1 microsecond
    * Here we assume 1 tick = 1 microsecond for simplicity
    * 
    * 
    * NEC protocol timings:
    * Start pulse: 9ms LOW + 4.5ms HIGH
    * Bit mark: 560us LOW
    * '0' space: 560us HIGH
    * '1' space: 1.69ms HIGH
    * Tolerance: +/- 20%
    * Capture time: 100ms
    * Max pulses: 100
*/

#include "infrared.h"

static int pulseCount = 0;
static Ifx_STM *stm = BSP_DEFAULT_TIMER;


uint32_t getTicks(void)
{
    return stm->TIM0.U;
}

void pulseIn(Pulse pulsebuffer[])
{
    uint32_t startTime = getTicks();
    pulseCount = 0;

    uint32_t lastState = IfxPort_getPinState(IR_PIN.port, IR_PIN.pinIndex);
    uint32_t stateStart = startTime;

    while (pulseCount < MAX_PULSES && (getTicks() - startTime < CAPTURE_TIME_TICKS))
    {
        uint32_t now = getTicks();
        uint32_t currentState = IfxPort_getPinState(IR_PIN.port, IR_PIN.pinIndex);

        if (currentState != lastState)
        {
            if (pulseCount < MAX_PULSES)
            {
                pulseBuffer[pulseCount].state = lastState;
                pulseBuffer[pulseCount].ticks = (uint32_t)(now - stateStart);
                pulseCount++;
            }

            lastState = currentState;
            stateStart = now;
        }
    }

    if (pulseCount < MAX_PULSES)
    {
        pulseBuffer[pulseCount].state = lastState;
        pulseBuffer[pulseCount].ticks = (uint32_t)(getTicks() - stateStart);
        pulseCount++;
    }
}

uint32_t IR_decodeFrame(Pulse pulseBuffer[])
{
    if (pulseCount < 2)
        return 0;

    int i = 0;

    while (i < pulseCount - 1)
    {
        if (pulseBuffer[i].state == LOW &&
            pulseBuffer[i].ticks > (NEC_START_HIGH_TICKS - NEC_TOLERANCE_TICKS * 3) &&
            pulseBuffer[i].ticks < (NEC_START_HIGH_TICKS + NEC_TOLERANCE_TICKS * 3) &&
            pulseBuffer[i + 1].state == HIGH &&
            pulseBuffer[i + 1].ticks > (NEC_START_LOW_TICKS - NEC_TOLERANCE_TICKS * 3) &&
            pulseBuffer[i + 1].ticks < (NEC_START_LOW_TICKS + NEC_TOLERANCE_TICKS * 3))
        {
            i += 2;
            break;
        }
        i++;
    }

    if (i >= pulseCount - 1)
        return 0;

    uint32_t result = 0;
    int bitIndex = 0;

    while (bitIndex < 32 && i < pulseCount - 1)
    {
        Pulse mark = pulseBuffer[i];
        Pulse space = pulseBuffer[i + 1];

        if (mark.state != LOW ||
            mark.ticks < (NEC_BIT_MARK_TICKS - NEC_TOLERANCE_TICKS) ||
            mark.ticks > (NEC_BIT_MARK_TICKS + NEC_TOLERANCE_TICKS))
        {
            return 0;
        }

        if (space.state != HIGH)
            return 0;

        if (space.ticks > (NEC_ONE_SPACE_TICKS - NEC_TOLERANCE_TICKS) &&
            space.ticks < (NEC_ONE_SPACE_TICKS + NEC_TOLERANCE_TICKS))
        {
            result |= (1UL << bitIndex);
        }
        else if (space.ticks > (NEC_ZERO_SPACE_TICKS - NEC_TOLERANCE_TICKS) &&
                 space.ticks < (NEC_ZERO_SPACE_TICKS + NEC_TOLERANCE_TICKS))
        {
        }
        else
        {
            return 0;
        }

        i += 2;
        bitIndex++;
    }

    if (bitIndex == 32)
    {
        return result;
    }

    return 0;
}
