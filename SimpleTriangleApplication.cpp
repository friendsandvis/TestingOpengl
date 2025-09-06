#include"SimpleTriangleApplication.h"


float triangleVerticies_ndc[] =
{
	0.5f,-0.5f,0.0f,//right bottom
	-0.5f,-0.5f,0.0f,//left bottom
	0.0f,0.5f,0.0f //top
};
void SimpleTriangleApplication::InitExtras()
{
	//shaders
	
	
	m_simpleVS = glCreateShader(GL_VERTEX_SHADER);
	m_simpleVS_source = new OpenglShader(L"shaders/simpleTriangleVS.glsl");
	CompileShaderInternal(m_simpleVS, *m_simpleVS_source);
	m_simplePS = glCreateShader(GL_FRAGMENT_SHADER);
	m_simplePS_source = new OpenglShader(L"shaders/simpleTrianglePS.glsl");
	CompileShaderInternal(m_simplePS, *m_simplePS_source);
	m_simpleShaderprogram = glCreateProgram();
	glAttachShader(m_simpleShaderprogram, m_simpleVS);
	glAttachShader(m_simpleShaderprogram, m_simplePS);
	glLinkProgram(m_simpleShaderprogram);
	glGenBuffers(1, &m_triangleVBO);
	glBindBuffer(GL_ARRAY_BUFFER, m_triangleVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(triangleVerticies_ndc), triangleVerticies_ndc, GL_STATIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, NULL);
	glGenVertexArrays(1, &m_triangleVAO);
	glBindVertexArray(m_triangleVAO);
	glBindBuffer(GL_ARRAY_BUFFER, m_triangleVBO);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)(0));
	glEnableVertexAttribArray(0);
	glBindVertexArray(NULL);
}
void SimpleTriangleApplication::Render()
{
	float clearcolour[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	ClearBackBuffer(clearcolour);
	glUseProgram(m_simpleShaderprogram);
	glBindVertexArray(m_triangleVAO);
	glDrawArrays(GL_TRIANGLES, 0, 3);
	RenderBase();
}

SimpleTriangleApplication::~SimpleTriangleApplication()
{
	if (m_simpleVS_source != nullptr)
	{
		delete m_simpleVS_source;
	}
	if(m_simplePS_source != nullptr)
	{
		delete m_simplePS_source;
	}
}
SimpleTriangleApplication::SimpleTriangleApplication()
	: m_simpleVS_source(nullptr),
	m_simplePS_source(nullptr)
{

}
void SimpleTriangleApplication::Destroy()
{

}
void SimpleTriangleApplication::CompileShaderInternal(unsigned int& shader, const OpenglShader& shaderSource)
{
	char* shadersourcecpy = new char[shaderSource.GetSource().length()];
	strcpy_s(shadersourcecpy, shaderSource.GetSource().length(), shaderSource.GetSource().c_str());
	glShaderSource(shader, 1, &shadersourcecpy, NULL);
	glCompileShader(shader);
	delete[] shadersourcecpy;
}