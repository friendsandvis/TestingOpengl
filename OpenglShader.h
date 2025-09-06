#pragma once
#include<string>
class OpenglShader
{
public:
	OpenglShader(std::wstring shaderFileName);
	~OpenglShader();
	const std::string& GetSource() const { return m_glslSourceCode; }
private:
	std::wstring m_shaderFileName;
	std::string m_glslSourceCode;
};
