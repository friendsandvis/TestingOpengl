#include"Model.h"
#include<glad/glad.h>

void Model::Init()
{
	glGenBuffers(1, &m_VBO);
	glGenVertexArrays(1, &m_VAO);
}
void Model::InitVAO()
{
	glBindVertexArray(m_VAO);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	switch (m_vertexVersion)
	{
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
	case VertexVersion::VERTEXVERSION1:
		m_numVerticies = vertexDataLen / 6;
		break;
	}
}
void Model::Draw()
{
	glBindVertexArray(m_VAO);
	if (m_UseIndexBuffer)
	{
		//not implemented
	}
	else
	{
		glDrawArrays(GL_TRIANGLES, 0,m_numVerticies);
	}
}