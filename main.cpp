#include"OpenglManager.h"
#include"GLFWWindmaker.h"
#include<cassert>
#include"SimpleTestApplication.h"
#define WINWIDTH 1920
#define WINHEIGHT 1080
int main()
{
	//windowing
	WindMaker* window = new GLFWWindMaker();
	window->CreateWind(WINWIDTH, WINHEIGHT, "testingOpengl");
	OpenglManager openglManager;
	OpenglApplicationManagerBase* openglAppManager = nullptr;
	openglAppManager = new SimpleTestApplication();
	openglManager.Init(window,openglAppManager);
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