#include"OpenglApplicationManagerBase.h"
#include"windmaker.h"
#include"GLFWWindmaker.h"

OpenglApplicationManagerBase::OpenglApplicationManagerBase()
{
	m_imguiAllowed = false;
	m_window = nullptr;
}
OpenglApplicationManagerBase::~OpenglApplicationManagerBase()
{

}

void OpenglApplicationManagerBase::Init(WindMaker* window)
{
	InitView(window);
	InitExtras();
}

void OpenglApplicationManagerBase::RenderBase()
{
	GLFWWindMaker* glfwWindow = dynamic_cast<GLFWWindMaker*>(m_window);
	if (glfwWindow != nullptr)
	{
		glfwSwapBuffers(glfwWindow->GetGLFWWindow());
	}
	else
	{
		assert(false);//not implemented for another window?
	}
}

void OpenglApplicationManagerBase::ClearBackBuffer(float clearcolour[4])
{
	glClearColor(clearcolour[0], clearcolour[1], clearcolour[2], clearcolour[3]);
	glClear(GL_COLOR_BUFFER_BIT);
}

void OpenglApplicationManagerBase::InitView(WindMaker* window)
{
	m_window = window;
	glViewport(0, 0, m_window->GetWidth(), m_window->GetHeight());

}
