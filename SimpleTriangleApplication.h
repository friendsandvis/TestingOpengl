#pragma once
#include"OpenglApplicationManagerBase.h"
#include"OpenglShader.h"
class SimpleTriangleApplication : public OpenglApplicationManagerBase
{
public:
	SimpleTriangleApplication();
	~SimpleTriangleApplication();
	void Render() override;
	void Destroy() override;
	void InitExtras() override;

private:
	void CompileShaderInternal(unsigned int& shader, const OpenglShader& shaderSource);
	unsigned int m_triangleVBO;
	unsigned int m_triangleVAO;
	OpenglShader* m_simpleVS_source;
	OpenglShader* m_simplePS_source;
	unsigned int m_simpleVS;
	unsigned int m_simplePS;
	unsigned int m_simpleShaderprogram;
	 
};