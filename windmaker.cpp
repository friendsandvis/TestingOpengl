#include"windmaker.h"
#include<assert.h>
#include"Renderable.h"

Renderable* ProcManager::openglManager = nullptr;
WindMaker::WindMaker()
	: m_GLFWinitialized(false),
	m_glfwWindow(nullptr)
{

}
WindMaker::~WindMaker()
{
	if (m_GLFWinitialized)
	{
		glfwTerminate();
	}
}
void WindMaker::CreateWind(unsigned width, unsigned height, std::string windowname)
{
	if (!m_GLFWinitialized)
	{
		glfwInit();
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		m_GLFWinitialized = true;
	}
	m_width = width;
	m_height = height;
	assert(m_GLFWinitialized);
	m_glfwWindow = glfwCreateWindow(m_width, m_height, windowname.c_str(), NULL, NULL);
}

void WindMaker::RunLoop(Renderable* openglManager)
{
	ProcManager::openglManager = openglManager;
	if (m_glfwWindow == nullptr)
	{
		return;
	}

	while (!glfwWindowShouldClose(m_glfwWindow))
	{
		// input
		
		//render
		if (ProcManager::openglManager != nullptr)
		{
			ProcManager::openglManager->Render();
		}
		//pool events  windowing system specific
		glfwPollEvents();
		
	}
}