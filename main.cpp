#include"OpenglManager.h"
#include"GLFWWindmaker.h"
#include"Win32WindMaker.h"
#include<cassert>
#include"SimpleTestApplication.h"
#include"SimpleTriangleApplication.h"
#include"SimpleQuadApplication.h"
#include"SimpleTexturedQuadApplication.h"
#include"SimpleModelApplication.h"
#include"WaveApplication.h"
#include<iostream>

#define WINWIDTH 1920
#define WINHEIGHT 1080
int main()
{
	//need to create other common aps like modeltest and sponza loading.
	std::cout << "0.quadApplication.\n";
	std::cout << "1.triangleApplication.\n";
	std::cout << "2.texturedquadApplication.\n";
	std::cout << "3.ModelApplication.\n";
	std::cout << "4.WaveApplication.\n";
	std::cout << "Enter App Number to run:-\n";
	int appnumber;
	std::cin >> appnumber;
	//windowing
	WindMaker* window = new Win32WindMaker();//new GLFWWindMaker();
	window->CreateWind(WINWIDTH, WINHEIGHT, "testingOpengl");
	OpenglManager openglManager;
	OpenglApplicationManagerBase* openglAppManager = nullptr;
	switch(appnumber)
	{
	case 0:
		openglAppManager = new SimpleQuadApplication(); break;
	case 1:
		openglAppManager = new SimpleTriangleApplication();break;
	case 2:
		openglAppManager = new SimpleTexturedQuadApplication(); break;
	case 3:
		openglAppManager = new SimpleModelApplication(); break;
	case 4:
		openglAppManager = new WaveApplication(); break;
	}
	WindowProcHook* windhook = dynamic_cast<WindowProcHook*>(openglAppManager);
	assert(windhook != nullptr);//because all applications derive from base app which is derived from interface
	ProcManager::SetProcHook(windhook);
	openglManager.Init(window,openglAppManager);
	//const GLubyte* versionString = glGetString(GL_VERSION);
	window->RunLoop(&openglManager);
	openglManager.Destroy();
	if (openglAppManager)
	{
		delete openglAppManager;
	}
	if (window)
	{
		delete window;
	}
	return 0;
}