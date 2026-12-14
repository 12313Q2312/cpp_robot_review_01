#include "Battery.h"

Battery::Battery() : Batterypower(100)
{
}

void Battery::charge(int val)
{
    if (val <= 0)
        return;

    if (val >= 100 - Batterypower)
        Batterypower = 100;
    else
        Batterypower += val;
}

void Battery::discharge(int val)
{
    if (val <= 0)
        return;

    if (val >= Batterypower)
        Batterypower = 0;
    else
        Batterypower -= val;
}

int Battery::getPower() const
{
    return this->Batterypower;
}
