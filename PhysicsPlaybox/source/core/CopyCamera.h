#pragma once
#include "renderer/Camera.h"

#include <GLM/gtc/quaternion.hpp>

class CopyCamera : public Camera
{
public:
	CopyCamera(Framebuffer& framebuffer);
	~CopyCamera();

	virtual glm::mat4& GetViewMatrix() override;
	virtual glm::mat4& GetProjectionMatrix() override;
	virtual glm::vec4  GetBackgroundColor() override;
	virtual Framebuffer& GetFramebuffer() override;
	virtual void Update(float deltaTime) override;

	void SetPosition(glm::vec3& position);
	void SetRotation(glm::quat& rotation);

	glm::vec3& GetPosition();
	glm::quat& GetRotation();
private:
	Framebuffer& m_Framebuffer;

	glm::vec3 m_Position = glm::vec3(0.0f, 1.0f, 0.0f);
	glm::quat m_Rotation = glm::quat(0.0f, 0.0f, 0.0f, 1.0f);

	glm::mat4 m_ViewMatrix = glm::mat4(1.0f);
	glm::mat4 m_ProjectionMatrix = glm::mat4(1.0f);
};
