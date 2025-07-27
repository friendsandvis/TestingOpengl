#pragma once
#include<GLFW/glfw3.h>
#include<string>

class Renderable;
class ProcManager
{
public:
	static Renderable* openglManager;
};

class WindMaker
{
public:
	WindMaker();
	~WindMaker();
	void CreateWind(unsigned width, unsigned height, std::string windowname);
	void RunLoop(Renderable* openglManager);
	GLFWwindow* GetGLFWWindow() { return m_glfwWindow; }
	unsigned int GetWidth() { return m_width; }
	unsigned int GetHeight() { return m_height; }
private:
	unsigned int m_width;
	unsigned int m_height;
	bool m_GLFWinitialized;
	GLFWwindow* m_glfwWindow;
	

};
