#include"SimpleModelApplication.h"
#include"BasicModelManager.h"
#include<assert.h>
void SimpleModelApplication::InitExtras()
{
	//shaders
	m_simpleVS = glCreateShader(GL_VERTEX_SHADER);
	m_simpleVS_source = new OpenglShader(L"shaders/simpleModelTestVS.glsl");
	CompileShaderInternal(m_simpleVS, *m_simpleVS_source);
	m_simplePS = glCreateShader(GL_FRAGMENT_SHADER);
	m_simplePS_source = new OpenglShader(L"shaders/simpleModelTestPS.glsl");
	CompileShaderInternal(m_simplePS, *m_simplePS_source);
	m_simpleShaderprogram = glCreateProgram();
	glAttachShader(m_simpleShaderprogram, m_simpleVS);
	glAttachShader(m_simpleShaderprogram, m_simplePS);
	glLinkProgram(m_simpleShaderprogram);
	BasicModelManager::InitPlaneModel(m_planeModel);
	BasicModelManager::InitCubeModel(m_cubeModel);
	m_mainCamera.SetCameraPosition(glm::vec3{ 0.0f,0.0f,5.0f });
	m_fpsCameraController.SetCameratoControl(&m_mainCamera);
	//using depth test in model test app.
	glEnable(GL_DEPTH_TEST);

}
void SimpleModelApplication::Render()
{
	float clearcolour[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	ClearBackBuffer(clearcolour);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glUseProgram(m_simpleShaderprogram);
	unsigned int projMatShaderLoc = OpenglShader::GetShaderUniformLoc(m_simpleShaderprogram, "projMat");
	unsigned int viewMatShaderLoc = OpenglShader::GetShaderUniformLoc(m_simpleShaderprogram, "viewMat");
	unsigned int modelMatShaderLoc = OpenglShader::GetShaderUniformLoc(m_simpleShaderprogram, "modelMat");
	glm::mat4 projMat = m_mainCamera.GetProjectionMat(false);
	glm::mat4 viewMat = m_mainCamera.GetViewMat();
	glm::mat4 modelMat = { 1.0f };
	float uniformScaleFact = 1.0f;
	modelMat = glm::scale(modelMat, glm::vec3(uniformScaleFact, uniformScaleFact, uniformScaleFact));
	glad_glUniformMatrix4fv(projMatShaderLoc, 1, GL_FALSE, glm::value_ptr(projMat));
	glad_glUniformMatrix4fv(viewMatShaderLoc, 1, GL_FALSE, glm::value_ptr(viewMat));
	glad_glUniformMatrix4fv(modelMatShaderLoc, 1, GL_FALSE, glm::value_ptr(modelMat));
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	m_cubeModel.Draw();
	RenderBase();
}

SimpleModelApplication::~SimpleModelApplication()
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
SimpleModelApplication::SimpleModelApplication()
	: m_simpleVS_source(nullptr),
	m_simplePS_source(nullptr)
{

}
void SimpleModelApplication::Destroy()
{

}
void SimpleModelApplication::CompileShaderInternal(unsigned int& shader, const OpenglShader& shaderSource)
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
void SimpleModelApplication::ProcessWindowProcEvent(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	m_fpsCameraController.ProcessWindowProcEvent(hwnd, uMsg, wParam, lParam);
}
void SimpleModelApplication::PreRenderUpdate()
{
	m_fpsCameraController.Update();
}