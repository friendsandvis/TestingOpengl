#include"OpenglManager.h"
#include"windmaker.h"
#include"OpenglApplicationManagerBase.h"
#include"Renderable.h"
#include"GLFWWindmaker.h"
#include"Win32WindMaker.h"
OpenglManager::OpenglManager()
	:m_appManager(nullptr),
	m_window(nullptr)
{

}
OpenglManager::~OpenglManager()
{

}
void OpenglManager::Init(WindMaker* window, OpenglApplicationManagerBase* appmanager)
{
	m_window = window;
	m_appManager = appmanager;
	GLFWWindMaker* glfwWindow = dynamic_cast<GLFWWindMaker*>(m_window);
	Win32WindMaker* win32Window = dynamic_cast<Win32WindMaker*>(m_window);
	if (glfwWindow != nullptr)
	{
		glfwMakeContextCurrent(glfwWindow->GetGLFWWindow());
	}
	else
	{
		
		assert(win32Window != nullptr);
		//create basic context to init
		win32Window->CreateFinalContext();
		win32Window->MakeContextCurrent();
	}
	if (glfwWindow != nullptr)
	{
		gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
	}
	else 
	{
		assert(win32Window != nullptr);
		gladLoadGLLoader((GLADloadproc)Win32WindMaker::GetGLFunctionPtr);
	}
	if (m_appManager)
	{
		m_appManager->Init(window);
	}
}

void OpenglManager::Render()
{
	if (m_appManager)
	{
		m_appManager->PreRenderUpdate();
		m_appManager->Render();
		m_appManager->PostRenderUpdate();
	}
}

void OpenglManager::Destroy()
{
	m_appManager->Destroy();
}