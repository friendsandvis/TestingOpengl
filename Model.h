#pragma once
#include"VertexManager.h"
class Model
{
public:
	void Init(VertexVersion vertVersion,bool useIndexBuffer = false);
	unsigned int& GetVBO() { return m_VBO; }
	void InitVertexData(const float* vertexData, const size_t vertexDataLen);
	void InitIndexData(const unsigned int* indeciesData, const size_t indexDataLen);
	void InitVAO();
	void SetVertexVersion(VertexVersion vertVersion)
	{
		m_vertexVersion = vertVersion;
	}
	void Draw();
private:
	unsigned int m_VBO;
	unsigned int m_EBO;
	unsigned int m_VAO;
	VertexVersion m_vertexVersion;
	size_t m_numVerticies = 0;
	size_t m_numIndicies = 0;
	bool m_UseIndexBuffer = false;
};