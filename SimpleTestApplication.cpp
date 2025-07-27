#include"SimpleTestApplication.h"
#include"windmaker.h"

void SimpleTestApplication::Render()
{
	float clearcolour[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	ClearBackBuffer(clearcolour);
	glfwSwapBuffers(m_window->GetGLFWWindow());
	//RenderBase();
}

SimpleTestApplication::~SimpleTestApplication()
{

}

void SimpleTestApplication::Destroy()
{

}