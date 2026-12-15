#pragma once
#include "Export.h"
class ENGINE_API Timer 
{
private:
    static float deltaTime;
    static double lastDeltaTime;

public:
    Timer();
    ~Timer();
    static void Update(float currentTime);
    static float GetDeltaTime();
};