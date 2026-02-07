#pragma once
#include<glad/glad.h>
#include"WindowProcHook.h"
#include"Camera.h"
class WindMaker;
class OpenglApplicationManagerBase: public WindowProcHook
{
public:
	void Init(WindMaker* window);
	void InitView(WindMaker* window);
	//basic necessary initialization of 
	virtual void Render() = 0;
	virtual void PreRenderUpdate() {}
	virtual void PostRenderUpdate() {}
	virtual void Destroy() {}
	virtual void IMGUIRenderAdditional() {}
	inline bool IsIMGUIAllowed()
	{
		return m_imguiAllowed;
	}
	void RenderBase();
	void ClearBackBuffer(float clearcolour[4],bool ClearDepth = true);
	OpenglApplicationManagerBase();
	virtual ~OpenglApplicationManagerBase();

protected:
	//a camera object representing the main camera for a basic application
	
	virtual void InitExtras() {}
	//imgui related
	bool m_imguiAllowed;
	WindMaker* m_window;
	Camera m_mainCamera;
};
