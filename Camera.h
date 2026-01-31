#pragma once
#include<glm/vec3.hpp>
#include<glm/mat4x4.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
class Camera
{
public:
	Camera();
	~Camera();
	glm::mat4 GetViewMat();
	glm::mat4 GetProjectionMat(bool ortho = false);
	void SetAspectRatio(unsigned int viewWidth, unsigned int viewHeight)
	{
		m_viewWidth = viewWidth;
		m_viewHeight = viewHeight;
		m_aspectRatio = ((float)viewWidth) / viewHeight;
	}
	glm::vec3 GetCameraForward() { return m_camForward; }
	glm::vec3 GetCameraPosition() { return m_camPos; }
	glm::vec3 GetTargetPosition() { return m_targetPos; }
	glm::vec3 GetCameraRight() { return m_camRight; }
	float GetFov() { return m_FovDegre; }
	void SetFov(float fovdegree);
	void SetCameraPosition(const glm::vec3& camPos) { m_camPos = camPos;}
	void SetTargetPos(const glm::vec3& targetPos) { m_targetPos = targetPos; }
	void UpdateVectors();
	void UpdateVectors(float pitch,float yaw);
private:
	glm::vec3 m_targetPos;
	glm::vec3 m_camPos;
	glm::vec3 m_camUp;
	glm::vec3 m_camForward;
	glm::vec3 m_camRight;
	float m_FovDegre;
	float m_Near;
	float m_Far;
	float m_aspectRatio;
	glm::mat4 m_projMat;
	glm::mat4 m_viewMat;
	unsigned int m_viewWidth;
	unsigned int m_viewHeight;
};


