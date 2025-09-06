#include"OpenglShader.h"
#include<iostream>
#include<fstream>
#include<cassert>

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