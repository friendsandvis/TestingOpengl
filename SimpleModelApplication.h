#pragma once
#include"OpenglApplicationManagerBase.h"
#include"OpenglShader.h"
#include"Model.h"
#include<string>
class SimpleModelApplication : public OpenglApplicationManagerBase
{
public:
	SimpleModelApplication();
	~SimpleModelApplication();
	void Render() override;
	void Destroy() override;
	void InitExtras() override;
private:
	void CompileShaderInternal(unsigned int& shader, const OpenglShader& shaderSource);

	Model m_planeModel;
	Model m_cubeModel;
	OpenglShader* m_simpleVS_source;
	OpenglShader* m_simplePS_source;
	unsigned int m_simpleVS;
	unsigned int m_simplePS;
	unsigned int m_simpleShaderprogram;

};