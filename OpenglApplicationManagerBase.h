#pragma once

class OpenglApplicationManagerBase
{
public:
	void Init();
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
	OpenglApplicationManagerBase();
	virtual ~OpenglApplicationManagerBase();

protected:
	//a camera object representing the main camera for a basic application
	
	virtual void InitExtras() {}
	//imgui related
	bool m_imguiAllowed;
};
