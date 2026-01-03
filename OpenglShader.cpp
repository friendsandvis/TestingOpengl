#include"OpenglShader.h"
#include<iostream>
#include<fstream>
#include<cassert>
#include<glad/glad.h>

OpenglShader::OpenglShader(std::wstring shaderFileName)
{
	m_shaderFileName = shaderFileName;
	std::fstream shaderfileStream(shaderFileName.c_str(), std::ios::in);
	assert(shaderfileStream.is_open());
	std::string shaderCodeLine;
	while (std::getline(shaderfileStream, shaderCodeLine))
	{
		m_glslSourceCode += shaderCodeLine;
		m_glslSourceCode += "\n";
	}
	m_glslSourceCode[m_glslSourceCode.length() - 1] = '\0';
	shaderfileStream.close();
}
OpenglShader::~OpenglShader()
{

}
unsigned int OpenglShader::GetShaderUniformLoc(unsigned int program, std::string uniformName)
{
	return glGetUniformLocation(program, uniformName.c_str());
}