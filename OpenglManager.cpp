#include"OpenglManager.h"
#include"windmaker.h"
#include"OpenglApplicationManagerBase.h"
#include"Renderable.h"
#include"GLFWWindmaker.h"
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
	if (glfwWindow != nullptr)
	{
		glfwMakeContextCurrent(glfwWindow->GetGLFWWindow());
	}
	else
	{
		assert(false);//not implemented for another window?
	}
	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
	m_appManager->Init(window);
}

void OpenglManager::Render()
{
	m_appManager->PreRenderUpdate();
	m_appManager->Render();
	m_appManager->PostRenderUpdate();
}

void OpenglManager::Destroy()
{
	m_appManager->Destroy();
}