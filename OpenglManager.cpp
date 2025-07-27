#include"OpenglManager.h"
#include"windmaker.h"
#include"OpenglApplicationManagerBase.h"
#include"Renderable.h"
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
	glfwMakeContextCurrent(window->GetGLFWWindow());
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