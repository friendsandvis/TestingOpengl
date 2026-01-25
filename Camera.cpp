#include"Camera.h"

Camera::Camera()
	: m_FovDegre(45.0f),
	m_Far(100.0f),
	m_Near(0.1f)
{
	m_camUp = glm::vec3{ 0.0f,1.0f,0.0f };
	m_camPos = glm::vec3{ 0.0f,0.0f,-3.0f };
	m_camForward = glm::vec3{ 0.0f,0.0f,1.0f };
}

Camera::~Camera()
{
}
glm::mat4 Camera::GetViewMat()
{
	glm::vec3 target = m_camPos + m_camForward;
	m_viewMat = glm::lookAt(m_camPos, target, m_camUp);
	return m_viewMat;
}
glm::mat4 Camera::GetProjectionMat(bool ortho)
{
	if (ortho)
	{
		m_projMat = glm::ortho(0.0f, static_cast<float>(m_viewWidth), 0.0f, static_cast<float>(m_viewHeight),m_Near,m_Far);
	}
	else
	{
		m_projMat = glm::perspective(glm::radians(m_FovDegre), m_aspectRatio, m_Near, m_Far);
	}
	return m_projMat;
}