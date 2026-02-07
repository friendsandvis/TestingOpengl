#include"OpenglApplicationManagerBase.h"
#include"windmaker.h"
#include"GLFWWindmaker.h"
#include"Win32WindMaker.h"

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
	m_mainCamera.SetAspectRatio(m_window->GetRenderableWidth(), m_window->GetRenderableHeight());
	InitExtras();
}

void OpenglApplicationManagerBase::RenderBase()
{
	GLFWWindMaker* glfwWindow = dynamic_cast<GLFWWindMaker*>(m_window);
	Win32WindMaker* win32Window = dynamic_cast<Win32WindMaker*>(m_window);
	if (glfwWindow != nullptr)
	{
		glfwSwapBuffers(glfwWindow->GetGLFWWindow());
	}
	else
	{
		assert(win32Window !=nullptr);
		win32Window->SwapBuffers();
	}
}

void OpenglApplicationManagerBase::ClearBackBuffer(float clearcolour[4], bool ClearDepth)
{
	glClearColor(clearcolour[0], clearcolour[1], clearcolour[2], clearcolour[3]);
	if (ClearDepth)
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}
	else
	{
		glClear(GL_COLOR_BUFFER_BIT);
	}
}

void OpenglApplicationManagerBase::InitView(WindMaker* window)
{
	m_window = window;
	glViewport(0, 0, m_window->GetRenderableWidth(), m_window->GetRenderableHeight());

}
