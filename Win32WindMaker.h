#pragma once
#include"windmaker.h"
#include<cassert>
#include"WindowProcHook.h"


class Renderable;
class Win32WindMaker : public WindMaker
{
public:
	Win32WindMaker();
	~Win32WindMaker();
	void CreateWind(unsigned width, unsigned height, std::string windowname) override;
	void RunLoop(Renderable* openglManager) override;
	inline HWND Gethwnd() { return m_hwnd; }
	void CreateBasicContext();
	void MakeBasicContextCurrent();
private:
	HWND m_hwnd;
	HDC m_windowDC;
	HGLRC m_BasicContext;
};