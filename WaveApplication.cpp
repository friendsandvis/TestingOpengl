#include"WaveApplication.h"
#include"BasicModelManager.h"
#include<assert.h>
void WaveApplication::InitExtras()
{
	//shaders
	m_bloodQuadVS = glCreateShader(GL_VERTEX_SHADER);
	m_bloodQuadVS_source = new OpenglShader(L"shaders/WaveBloodQuadVS.glsl");
	CompileShaderInternal(m_bloodQuadVS, *m_bloodQuadVS_source);
	m_bloodQuadPS = glCreateShader(GL_FRAGMENT_SHADER);
	m_bloodQuadPS_source = new OpenglShader(L"shaders/WaveBloodQuadPS.glsl");
	CompileShaderInternal(m_bloodQuadPS, *m_bloodQuadPS_source);
	m_bloodQuadShaderprogram = glCreateProgram();
	glAttachShader(m_bloodQuadShaderprogram, m_bloodQuadVS);
	glAttachShader(m_bloodQuadShaderprogram, m_bloodQuadPS);
	glLinkProgram(m_bloodQuadShaderprogram);
	BasicModelManager::InitPlaneModel(m_planeModel);
	BasicModelManager::InitCubeModel(m_cubeModel);
	m_mainCamera.SetCameraPosition(glm::vec3{ 0.0f,0.0f,5.0f });
	m_fpsCameraController.SetCameratoControl(&m_mainCamera);
	//using depth test in model test app.
	glEnable(GL_DEPTH_TEST);

}
void WaveApplication::Render()
{
	float clearcolour[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	ClearBackBuffer(clearcolour);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glUseProgram(m_bloodQuadShaderprogram);
	unsigned int projMatShaderLoc = OpenglShader::GetShaderUniformLoc(m_bloodQuadShaderprogram, "projMat");
	unsigned int viewMatShaderLoc = OpenglShader::GetShaderUniformLoc(m_bloodQuadShaderprogram, "viewMat");
	unsigned int modelMatShaderLoc = OpenglShader::GetShaderUniformLoc(m_bloodQuadShaderprogram, "modelMat");
	glm::mat4 projMat = m_mainCamera.GetProjectionMat(false);
	glm::mat4 viewMat = m_mainCamera.GetViewMat();
	glm::mat4 modelMat = { 1.0f };
	float uniformScaleFact = 3.0f;
	modelMat = glm::scale(modelMat, glm::vec3(uniformScaleFact, uniformScaleFact, uniformScaleFact));
	modelMat *= glm::rotate(modelMat, glm::radians(-90.0f), glm::vec3{ 1.0f,0.0f,0.0f });
	glad_glUniformMatrix4fv(projMatShaderLoc, 1, GL_FALSE, glm::value_ptr(projMat));
	glad_glUniformMatrix4fv(viewMatShaderLoc, 1, GL_FALSE, glm::value_ptr(viewMat));
	glad_glUniformMatrix4fv(modelMatShaderLoc, 1, GL_FALSE, glm::value_ptr(modelMat));
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	m_planeModel.Draw();
	RenderBase();
}

WaveApplication::~WaveApplication()
{
	if (m_bloodQuadVS_source != nullptr)
	{
		delete m_bloodQuadVS_source;
	}
	if (m_bloodQuadPS_source != nullptr)
	{
		delete m_bloodQuadPS_source;
	}
}
WaveApplication::WaveApplication()
	: m_bloodQuadVS_source(nullptr),
	m_bloodQuadPS_source(nullptr)
{

}
void WaveApplication::Destroy()
{

}
void WaveApplication::CompileShaderInternal(unsigned int& shader, const OpenglShader& shaderSource)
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
void WaveApplication::ProcessWindowProcEvent(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	m_fpsCameraController.ProcessWindowProcEvent(hwnd, uMsg, wParam, lParam);
}
void WaveApplication::PreRenderUpdate()
{
	m_fpsCameraController.Update();
}