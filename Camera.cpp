#include"Camera.h"

Camera::Camera()
	: m_FovDegre(45.0f),
	m_Far(100.0f),
	m_Near(0.1f)
{
	m_camUp = glm::vec3{ 0.0f,1.0f,0.0f };
	m_camPos = glm::vec3{ 0.0f,0.0f,3.0f };
	m_camForward = glm::normalize(m_targetPos - m_camPos);
	m_targetPos = glm::vec3{ 0.0f,0.0f,0.0f };
	m_camRight = glm::normalize(glm::cross(m_camForward, m_camUp));
}

Camera::~Camera()
{
}
glm::mat4 Camera::GetViewMat()
{
	m_camForward = glm::normalize(m_targetPos - m_camPos);
	m_viewMat = glm::lookAt(m_camPos, m_targetPos, m_camUp);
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
void Camera::UpdateVectors()
{
	m_camForward = glm::normalize(m_targetPos - m_camPos);
}
void Camera::UpdateVectors(float pitch, float yaw)
{
	glm::vec3 camDirectionNew = {0.0f,0.0f,0.0f};
	camDirectionNew.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	camDirectionNew.y = sin(glm::radians(pitch));
	camDirectionNew.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	camDirectionNew = glm::normalize(camDirectionNew);
	float distToTarget =  glm::length(m_targetPos - m_camPos);
	m_targetPos = m_camPos + camDirectionNew * distToTarget;
}
void Camera::SetFov(float fovdegree)
{
	if (fovdegree >= 90)
	{
		fovdegree -= 45.0f;
	}
	else if (fovdegree <= 0.0f)
	{
		fovdegree += 45.0f;
	}
	m_FovDegre = fovdegree;
}