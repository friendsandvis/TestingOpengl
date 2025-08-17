#pragma once
#include<string>
#include"Renderable.h"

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
	virtual void CreateWind(unsigned width, unsigned height, std::string windowname) = 0;
	virtual void RunLoop(Renderable* openglManager) = 0;
	unsigned int GetWidth() { return m_width; }
	unsigned int GetHeight() { return m_height; }
protected:
	unsigned int m_width;
	unsigned int m_height;
	

};
