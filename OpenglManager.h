#pragma once
#include<glad/glad.h>
#include"Renderable.h"
class WindMaker;
class OpenglApplicationManagerBase;
class OpenglManager: public Renderable
{
public:
	OpenglManager();
	~OpenglManager();
	void Init(WindMaker* window, OpenglApplicationManagerBase* appmanager);
	void Render() override;
	void Destroy();
	OpenglApplicationManagerBase* m_appManager;
private:
	WindMaker* m_window;
};