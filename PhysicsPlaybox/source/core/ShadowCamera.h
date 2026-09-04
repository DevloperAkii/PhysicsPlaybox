#pragma once
#include "renderer/Camera.h"

#include <glm/gtc/matrix_transform.hpp>

class ShadowCamera : public Camera 
{
public:
	ShadowCamera(Framebuffer& framebuffer) : m_Framebuffer(framebuffer) { }
	~ShadowCamera(){ }

	virtual glm::mat4& GetViewMatrix() override
	{
		return m_ViewMatrix;
	}
	virtual glm::mat4& GetProjectionMatrix() override
	{
		return m_ProjectionMatrix;
	}
	virtual glm::vec4  GetBackgroundColor() override
	{
		return glm::vec4(0.1f);
	}
	virtual Framebuffer& GetFramebuffer() override
	{
		return m_Framebuffer;
	}
	virtual void Update(float deltaTime) override 
	{
		//m_ViewMatrix = glm::lookAt(glm::vec3());
		m_ProjectionMatrix = glm::ortho(10.0f, -10.0f, 10.0f, 10.0f, 0.1f, 7.5f);
	}
private:
	glm::mat4 m_ViewMatrix = glm::mat4(1.0f);
	glm::mat4 m_ProjectionMatrix = glm::mat4(1.0f);
	Framebuffer& m_Framebuffer;
};