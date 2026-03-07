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
	m_mainCamera.SetCameraPosition(glm::vec3{ 3.0f,3.0f,25.0f });
	m_mainCamera.SetTargetPos(glm::vec3{ 0.0f,0.0f,0.0f });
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
	unsigned int projMat_shaderLoc = OpenglShader::GetShaderUniformLoc(m_bloodQuadShaderprogram, "projMat");
	unsigned int viewMat_shaderLoc = OpenglShader::GetShaderUniformLoc(m_bloodQuadShaderprogram, "viewMat");
	unsigned int modelMat_shaderLoc = OpenglShader::GetShaderUniformLoc(m_bloodQuadShaderprogram, "modelMat");
	unsigned int modelAlbedo_shaderLoc = OpenglShader::GetShaderUniformLoc(m_bloodQuadShaderprogram, "albedoCol");
	glm::mat4 projMat = m_mainCamera.GetProjectionMat(false);
	glm::mat4 viewMat = m_mainCamera.GetViewMat();
	
	
	glad_glUniformMatrix4fv(projMat_shaderLoc, 1, GL_FALSE, glm::value_ptr(projMat));
	glad_glUniformMatrix4fv(viewMat_shaderLoc, 1, GL_FALSE, glm::value_ptr(viewMat));
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	//-----------------draw blood quad
	glm::vec3 albedoCol_bloodQuad = glm::vec3{ 1.0f,0.0f,0.0f };
	float uniformScaleFact_bloodQuad = 3.0f;
	glm::mat4 modelMat_bloodQuad = { 1.0f };
	modelMat_bloodQuad = glm::scale(modelMat_bloodQuad, glm::vec3(uniformScaleFact_bloodQuad, uniformScaleFact_bloodQuad, uniformScaleFact_bloodQuad));
	modelMat_bloodQuad *= glm::rotate(modelMat_bloodQuad, glm::radians(-90.0f), glm::vec3{ 1.0f,0.0f,0.0f });
	glad_glUniform3fv(modelAlbedo_shaderLoc, 1, glm::value_ptr(albedoCol_bloodQuad));
	glad_glUniformMatrix4fv(modelMat_shaderLoc, 1, GL_FALSE, glm::value_ptr(modelMat_bloodQuad));
	
	m_planeModel.Draw();
	//-----------------draw object to float
	glm::vec3 albedoCol_FloatObj = glm::vec3{ 0.0f,1.0f,0.0f };
	glad_glUniform3fv(modelAlbedo_shaderLoc, 1, glm::value_ptr(albedoCol_FloatObj));
	float uniformScaleFact_FloatObj = 0.75f;
	glm::mat4 modelMat_FloatObj = { 1.0f };
	glm::vec3 objectPos_FloatObj = glm::vec3{ 0.0f,1.0f,0.0f };
	modelMat_FloatObj = glm::scale(modelMat_FloatObj, glm::vec3(uniformScaleFact_FloatObj, uniformScaleFact_FloatObj, uniformScaleFact_FloatObj));
	modelMat_FloatObj *= glm::translate(modelMat_FloatObj, objectPos_FloatObj);
	glad_glUniformMatrix4fv(modelMat_shaderLoc, 1, GL_FALSE, glm::value_ptr(modelMat_FloatObj));
	m_cubeModel.Draw();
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