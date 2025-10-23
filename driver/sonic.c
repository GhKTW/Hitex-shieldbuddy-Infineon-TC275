/*
    * sonic.c
    * Ultrasonic Sensor Driver
    * This module initializes and reads distance measurements from an ultrasonic sensor.
    * 
    * Ultrasonic sensor timings:
    * Trigger pulse: 10us HIGH
    * Echo pulse width to distance conversion: distance (cm) = (pulse duration in microseconds) * 0.017
    * Maximum measurable distance: 20 cm
    * Capture timeout: 50ms

*/
#include "IfxStm.h"
#include "IfxCpu.h"
#include "IfxPort.h"
#include "IfxPort_PinMap.h"
#include "IfxStm_reg.h"
#include "Ifx_TypesReg.h"
#include "Bsp.h"
#include <stdint.h>

#include "sonic.h"

#define TRIG IfxPort_P00_9
#define ECHO IfxPort_P00_10

#define HIGH IfxPort_State_high

#define MAXIMUM_DISTANCE 20

static Ifx_TickTime timeout_ticks;
static Ifx_STM *stm = BSP_DEFAULT_TIMER;

void initSonic ()
{
    // Trigger 핀 설정
    IfxPort_setPinModeOutput(TRIG.port, TRIG.pinIndex, IfxPort_OutputMode_pushPull, IfxPort_OutputIdx_general);
    IfxPort_setPinLow(TRIG.port, TRIG.pinIndex);

    // Echo 핀 설정
    IfxPort_setPinModeInput(ECHO.port, ECHO.pinIndex, IfxPort_InputMode_pullDown);

    timeout_ticks = IfxStm_getTicksFromMilliseconds(BSP_DEFAULT_TIMER, 50);
}

uint32 readSonic ()
{
    uint32 pulseStart = 0, pulseEnd = 0;
    float distance = 0;

    Ifx_TickTime ticks2us = IfxStm_getTicksFromMicroseconds(BSP_DEFAULT_TIMER, 2);
    Ifx_TickTime ticks10us = IfxStm_getTicksFromMicroseconds(BSP_DEFAULT_TIMER, 10);

    // Trig
    IfxPort_setPinLow(TRIG.port, TRIG.pinIndex);
    waitTime(ticks2us);
    IfxPort_setPinHigh(TRIG.port, TRIG.pinIndex);
    waitTime(ticks10us);
    IfxPort_setPinLow(TRIG.port, TRIG.pinIndex);

    // ECHO 핀이 HIGH 될 때까지 대기
    uint32 timeoutStart = stm->TIM0.U;
    while (IfxPort_getPinState(ECHO.port, ECHO.pinIndex) != HIGH) {
        if ((stm->TIM0.U - timeoutStart) > timeout_ticks)
            return MAXIMUM_DISTANCE;
    }
    pulseStart = stm->TIM0.U;

    // ECHO 핀이 LOW 될 때까지 대기
    while (IfxPort_getPinState(ECHO.port, ECHO.pinIndex) == HIGH) {
        if ((stm->TIM0.U - pulseStart) > timeout_ticks)
            return MAXIMUM_DISTANCE;
    }
    pulseEnd = stm->TIM0.U;

    uint32 duration = pulseEnd - pulseStart;
    distance = (uint32)((duration) * 0.00017);

    if (distance > 0 && distance <= MAXIMUM_DISTANCE)
        return (uint32)distance;
    else
        return MAXIMUM_DISTANCE;
}
