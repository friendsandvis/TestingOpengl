#include"OpenglManager.h"
#include"windmaker.h"
#include<assert.h>
#include"SimpleTestApplication.h"
#define WINWIDTH 1920
#define WINHEIGHT 1080
int main()
{
	//windowing
	WindMaker window;
	window.CreateWind(WINWIDTH, WINHEIGHT, "testingOpengl");
	OpenglManager openglManager;
	OpenglApplicationManagerBase* openglAppManager = nullptr;
	openglAppManager = new SimpleTestApplication();
	openglManager.Init(&window,openglAppManager);
	window.RunLoop(&openglManager);
	openglManager.Destroy();
	if (openglAppManager)
	{
		delete openglAppManager;
	}
	return 0;
}