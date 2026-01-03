#include"SimpleTexturedQuadApplication.h"
#include"BasicModelManager.h"
#include<assert.h>
#define STB_IMAGE_IMPLEMENTATION
#include<stb_image.h>
void SimpleTexturedQuadApplication::InitExtras()
{
	//shaders


	m_simpleVS = glCreateShader(GL_VERTEX_SHADER);
	m_simpleVS_source = new OpenglShader(L"shaders/simpleTexturedQuadVS.glsl");
	CompileShaderInternal(m_simpleVS, *m_simpleVS_source);
	m_simplePS = glCreateShader(GL_FRAGMENT_SHADER);
	m_simplePS_source = new OpenglShader(L"shaders/simpleTexturedQuadPS.glsl");
	CompileShaderInternal(m_simplePS, *m_simplePS_source);
	m_simpleShaderprogram = glCreateProgram();
	glAttachShader(m_simpleShaderprogram, m_simpleVS);
	glAttachShader(m_simpleShaderprogram, m_simplePS);
	glLinkProgram(m_simpleShaderprogram);
	BasicModelManager::InitPlaneModel(m_planeModel);

	//texture
	glGenTextures(1, &m_texture);
	//load texture
	int imgwidth, imgheight, nrChannels;
	unsigned char* imgdata = stbi_load("Textures/awesomeface.png", &imgwidth, &imgheight, &nrChannels, 0);
	glBindTexture(GL_TEXTURE_2D, m_texture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, imgwidth, imgheight, 0, GL_RGBA, GL_UNSIGNED_BYTE, imgdata);
	glGenerateMipmap(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D,0);
	stbi_image_free(imgdata);

}
void SimpleTexturedQuadApplication::Render()
{
	float clearcolour[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	ClearBackBuffer(clearcolour);
	glUseProgram(m_simpleShaderprogram);
	unsigned int projMatShaderLoc = OpenglShader::GetShaderUniformLoc(m_simpleShaderprogram, "projMat");
	unsigned int viewMatShaderLoc = OpenglShader::GetShaderUniformLoc(m_simpleShaderprogram, "viewMat");
	unsigned int modelMatShaderLoc = OpenglShader::GetShaderUniformLoc(m_simpleShaderprogram, "modelMat");
	glm::mat4 projMat = m_mainCamera.GetProjectionMat();
	glm::mat4 viewMat = m_mainCamera.GetViewMat();
	glm::mat4 modelMat = { 1.0f };
	float uniformScaleFact = 1.0f;
	modelMat = glm::scale(modelMat, glm::vec3(uniformScaleFact, uniformScaleFact, uniformScaleFact));
	glad_glUniformMatrix4fv(projMatShaderLoc, 1, GL_FALSE, glm::value_ptr(projMat));
	glad_glUniformMatrix4fv(viewMatShaderLoc, 1, GL_FALSE, glm::value_ptr(viewMat));
	glad_glUniformMatrix4fv(modelMatShaderLoc, 1, GL_FALSE, glm::value_ptr(modelMat));
	glBindTexture(GL_TEXTURE_2D, m_texture);
	m_planeModel.Draw();
	RenderBase();
}

SimpleTexturedQuadApplication::~SimpleTexturedQuadApplication()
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
SimpleTexturedQuadApplication::SimpleTexturedQuadApplication()
	: m_simpleVS_source(nullptr),
	m_simplePS_source(nullptr)
{

}
void SimpleTexturedQuadApplication::Destroy()
{

}
void SimpleTexturedQuadApplication::CompileShaderInternal(unsigned int& shader, const OpenglShader& shaderSource)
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