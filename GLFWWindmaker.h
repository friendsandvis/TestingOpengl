#pragma once
#include<GLFW/glfw3.h>
#include"windmaker.h"
#include<cassert>

class Renderable;
class GLFWWindMaker : public WindMaker
{
public:
	GLFWWindMaker();
	~GLFWWindMaker();
	void CreateWind(unsigned width, unsigned height, std::string windowname) override;
	void RunLoop(Renderable* openglManager) override;
	GLFWwindow* GetGLFWWindow() { return m_glfwWindow; }
private:
	bool m_GLFWinitialized;
	GLFWwindow* m_glfwWindow;
};