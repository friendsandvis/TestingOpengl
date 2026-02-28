#pragma once
#include"OpenglApplicationManagerBase.h"
#include"OpenglShader.h"
#include"Model.h"
#include<string>
#include"CameraMovementManager.h"
class WaveApplication : public OpenglApplicationManagerBase
{
public:
	WaveApplication();
	~WaveApplication();
	void PreRenderUpdate() override;
	void Render() override;
	void Destroy() override;
	void InitExtras() override;
	void ProcessWindowProcEvent(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) override;
private:
	void CompileShaderInternal(unsigned int& shader, const OpenglShader& shaderSource);

	Model m_planeModel;
	Model m_cubeModel;
	OpenglShader* m_bloodQuadVS_source;
	OpenglShader* m_bloodQuadPS_source;
	unsigned int m_bloodQuadVS;
	unsigned int m_bloodQuadPS;
	unsigned int m_bloodQuadShaderprogram;
	unsigned int m_floatObjVS;
	unsigned int m_floatObjPS;
	unsigned int m_floatObjShaderprogram;
	FPSCameraController m_fpsCameraController;

};