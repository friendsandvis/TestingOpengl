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
private:
	glm::vec3 m_camPos;
	glm::vec3 m_camUp;
	glm::vec3 m_camForward;
	float m_FovDegre;
	float m_Near;
	float m_Far;
	float m_aspectRatio;
	glm::mat4 m_projMat;
	glm::mat4 m_viewMat;
	unsigned int m_viewWidth;
	unsigned int m_viewHeight;
};


