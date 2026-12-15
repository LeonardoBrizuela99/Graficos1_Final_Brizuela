#include "Timer.h"
#include "GLFW/glfw3.h"

float Timer::deltaTime = 0;
double Timer::lastDeltaTime = glfwGetTime();

Timer::Timer()
{
	lastDeltaTime = 0;
}

Timer::~Timer()
{

}

void Timer::Update(float currentTime)
{
	deltaTime = currentTime - lastDeltaTime;
	lastDeltaTime = currentTime;
}

float Timer::GetDeltaTime()
{
	return deltaTime;
}