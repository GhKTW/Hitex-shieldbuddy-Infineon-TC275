/*
    * lineTracer.c
    * Line Tracer Sensor Driver
    * This module initializes and reads the state of three line tracer sensors.
*/
#include "IfxPort.h"
#include "IfxPort_PinMap.h"
#include "lineTracer.h"

#define LINE_L IfxPort_P14_0
#define LINE_M IfxPort_P15_6
#define LINE_R IfxPort_P00_8


void initLineTracer()
{
    IfxPort_setPinModeInput(LINE_L.port, LINE_L.pinIndex, IfxPort_InputMode_pullUp);
    IfxPort_setPinModeInput(LINE_M.port, LINE_M.pinIndex, IfxPort_InputMode_pullUp);
    IfxPort_setPinModeInput(LINE_R.port, LINE_R.pinIndex, IfxPort_InputMode_pullUp);
}

void readLineTracer(int* LineTracerArr)
{
    LineTracerArr[0] = IfxPort_getPinState(LINE_L.port, LINE_L.pinIndex);
    LineTracerArr[1] = IfxPort_getPinState(LINE_M.port, LINE_M.pinIndex);
    LineTracerArr[2] = IfxPort_getPinState(LINE_R.port, LINE_R.pinIndex);
}


//        readLineTracer(&LineTracerArr);
//        if (!LineTracerArr[0] || !LineTracerArr[1] || !LineTracerArr[2])
//            setLEDHigh();
//        setLEDLow();
