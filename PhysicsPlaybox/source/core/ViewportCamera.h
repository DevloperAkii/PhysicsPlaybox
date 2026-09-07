#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

#include "Window.h"
#include "Renderer/Camera.h"
#include "renderer/Framebuffer.h"


class ViewportCamera : public Camera
{
public:
	ViewportCamera(Framebuffer& framebuffer);
	~ViewportCamera();

	virtual glm::mat4& GetViewMatrix() override;
	virtual glm::mat4& GetProjectionMatrix() override;
	virtual glm::vec4  GetBackgroundColor() override;
	virtual Framebuffer& GetFramebuffer() override;
	virtual void Update(float deltaTime) override;

	void SetPosition(glm::vec3 newPosition);
	void SetForward(glm::vec3 newForward);

	void SetBackgroundColor(glm::vec4 newColor);
	bool IsMoving();

	glm::vec3& GetPosition();
	glm::quat& GetRotation();
	glm::vec3& GetForward();
private:
	void UpdateCameraVector();
	void ProcessKeyboard(float deltaTime);
	void ProcessMouseMovement();
private:
	glm::vec4 m_ClearColor = glm::vec4(0.1f);

	glm::vec3 m_Position = glm::vec3(0.0f, 0.0f, 10.0f);
	glm::vec3 m_Front = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 m_Up = glm::vec3(0.0f, 1.0f, 0.0f);
	glm::vec3 m_Right = glm::vec3(1.0f, 0.0f, 0.0f);
	glm::vec3 m_WorldUp = glm::vec3(0.0f, 1.0f, 0.0f);

	glm::quat m_Rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);

	float m_LastX = 0.0f;
	float m_LastY = 0.0f;

	bool m_FirstMouse = true;

	bool m_Moving = false;
	// euler Angles
	float m_Yaw = -90.0f;
	float m_Pitch = 0.0f;

	float m_FieldOfView = 60.0f;
	float m_NearPlane = 0.1f, m_FarPlane = 10000.0f;

	float m_MovementSpeed = 5.0f;
	float m_MouseSensitivity = 0.1f;

	Framebuffer& m_Framebuffer;

	glm::mat4 m_ViewMatrix = glm::mat4(1.0f);
	glm::mat4 m_ProjectionMatrix = glm::mat4(1.0f);
};