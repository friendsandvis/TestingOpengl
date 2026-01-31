#pragma once
#include"Camera.h"

#include<Windows.h>
//this class controls the movement of camera in fps camera style
class FPSCameraController
{
public:
	FPSCameraController();
	~FPSCameraController();
	void SetCameratoControl(Camera* cameratocontrol) { m_cameratocontrol = cameratocontrol; }
	void ProcessWindowProcEvent(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	void Update();
	void ResetMouseFirstMove() { m_mousefirstmove = true; }
	bool MouseMoveProcessingAllowed() { return m_allowMouseMevementProcessing; }
	void AllowMouseMovementProcessing(bool allowMouseMovements) { m_allowMouseMevementProcessing = allowMouseMovements; }
private:
	Camera* m_cameratocontrol;
	float m_movefrontbackmodifier, m_moveleftrightmodifier;
	//requirnments to control camera movement via mouse
	float m_camyaw, m_campitch;
	int m_lastmouseXpos, m_lastmouseYpos;
	bool m_mousefirstmove;
	bool m_allowMouseMevementProcessing;
};