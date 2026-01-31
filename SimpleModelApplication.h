#pragma once
#include"OpenglApplicationManagerBase.h"
#include"OpenglShader.h"
#include"Model.h"
#include<string>
#include"CameraMovementManager.h"
class SimpleModelApplication : public OpenglApplicationManagerBase
{
public:
	SimpleModelApplication();
	~SimpleModelApplication();
	void PreRenderUpdate() override;
	void Render() override;
	void Destroy() override;
	void InitExtras() override;
	void ProcessWindowProcEvent(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) override;
private:
	void CompileShaderInternal(unsigned int& shader, const OpenglShader& shaderSource);

	Model m_planeModel;
	Model m_cubeModel;
	OpenglShader* m_simpleVS_source;
	OpenglShader* m_simplePS_source;
	unsigned int m_simpleVS;
	unsigned int m_simplePS;
	unsigned int m_simpleShaderprogram;
	FPSCameraController m_fpsCameraController;

};