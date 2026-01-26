#include"Model.h"
#include<glad/glad.h>
#include<cassert>

void Model::Init(VertexVersion vertVersion,bool useIndexBuffer)
{
	m_vertexVersion = vertVersion;
	m_UseIndexBuffer = useIndexBuffer;
	glGenBuffers(1, &m_VBO);
	glGenVertexArrays(1, &m_VAO);
	if (useIndexBuffer)
	{
		glGenBuffers(1, &m_EBO);
	}
}
void Model::InitVAO()
{
	glBindVertexArray(m_VAO);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	if (m_UseIndexBuffer)
	{
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
	}
	switch (m_vertexVersion)
	{
	case VERTEXVERSION0:
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(0));
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
		glEnableVertexAttribArray(0);
		glEnableVertexAttribArray(2);
		break;
	case VERTEXVERSION1:
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(0));
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
		glEnableVertexAttribArray(0);
		glEnableVertexAttribArray(1);
		break;
	}
	glBindVertexArray(0);
}
void Model::InitVertexData(const float* vertexData, const size_t vertexDataLen)
{
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	glBufferData(GL_ARRAY_BUFFER,sizeof(float) * vertexDataLen, vertexData, GL_STATIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	//determine num verticies
	switch (m_vertexVersion)
	{
	case VertexVersion::VERTEXVERSION0:
		m_numVerticies = vertexDataLen / 5;
		break;
	case VertexVersion::VERTEXVERSION1:
		m_numVerticies = vertexDataLen / 6;
		break;
	}
}
void Model::InitIndexData(const unsigned int* indeciesData, const size_t indexDataLen)
{
	assert(m_UseIndexBuffer);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * indexDataLen, indeciesData, GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	m_numIndicies = indexDataLen;
}
void Model::Draw()
{
	glBindVertexArray(m_VAO);
	if (m_UseIndexBuffer)
	{
		//not implemented
		glDrawElements(GL_TRIANGLES,m_numIndicies,GL_UNSIGNED_INT,0);
	}
	else
	{
		glDrawArrays(GL_TRIANGLES, 0,m_numVerticies);
	}
}