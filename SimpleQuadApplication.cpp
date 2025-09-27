#include"SimpleQuadApplication.h"
#include"BasicModelManager.h"
#include<assert.h>
void SimpleQuadApplication::InitExtras()
{
	//shaders


	m_simpleVS = glCreateShader(GL_VERTEX_SHADER);
	m_simpleVS_source = new OpenglShader(L"shaders/simpleQuadVS.glsl");
	CompileShaderInternal(m_simpleVS, *m_simpleVS_source);
	m_simplePS = glCreateShader(GL_FRAGMENT_SHADER);
	m_simplePS_source = new OpenglShader(L"shaders/simpleQuadPS.glsl");
	CompileShaderInternal(m_simplePS, *m_simplePS_source);
	m_simpleShaderprogram = glCreateProgram();
	glAttachShader(m_simpleShaderprogram, m_simpleVS);
	glAttachShader(m_simpleShaderprogram, m_simplePS);
	glLinkProgram(m_simpleShaderprogram);
	BasicModelManager::InitPlaneModel(m_planeModel);
}
void SimpleQuadApplication::Render()
{
	float clearcolour[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	ClearBackBuffer(clearcolour);
	glUseProgram(m_simpleShaderprogram);
	m_planeModel.Draw();
	RenderBase();
}

SimpleQuadApplication::~SimpleQuadApplication()
{
	if (m_simpleVS_source != nullptr)
	{
		delete m_simpleVS_source;
	}
	if (m_simplePS_source != nullptr)
	{
		delete m_simplePS_source;
	}
}
SimpleQuadApplication::SimpleQuadApplication()
	: m_simpleVS_source(nullptr),
	m_simplePS_source(nullptr)
{

}
void SimpleQuadApplication::Destroy()
{

}
void SimpleQuadApplication::CompileShaderInternal(unsigned int& shader, const OpenglShader& shaderSource)
{
	char* shadersourcecpy = new char[shaderSource.GetSource().length()];
	strcpy_s(shadersourcecpy, shaderSource.GetSource().length(), shaderSource.GetSource().c_str());
	glShaderSource(shader, 1, &shadersourcecpy, NULL);
	glCompileShader(shader);
	GLint compileSucess;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &compileSucess);
	if (!compileSucess)
	{
		char shaderinfo[256];
		glGetShaderInfoLog(shader, 256, NULL, shaderinfo);
		assert(compileSucess);
	}
	delete[] shadersourcecpy;
}