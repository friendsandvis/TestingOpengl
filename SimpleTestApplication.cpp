#include"SimpleTestApplication.h"

void SimpleTestApplication::Render()
{
	float clearcolour[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	ClearBackBuffer(clearcolour);
	RenderBase();
}

SimpleTestApplication::~SimpleTestApplication()
{

}

void SimpleTestApplication::Destroy()
{

}