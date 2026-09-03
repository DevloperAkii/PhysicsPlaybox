#include "CopyCamera.h"

CopyCamera::CopyCamera(Framebuffer& framebuffer) : m_Framebuffer(framebuffer)
{
}

CopyCamera::~CopyCamera()
{
}

glm::mat4& CopyCamera::GetViewMatrix()
{
	return m_ViewMatrix;
}

glm::mat4& CopyCamera::GetProjectionMatrix()
{
	return m_ProjectionMatrix;
}

glm::vec4 CopyCamera::GetBackgroundColor()
{
	return glm::vec4(0.1f);
}

Framebuffer& CopyCamera::GetFramebuffer()
{
	return m_Framebuffer;
}

void CopyCamera::Update(float deltaTime)
{
	glm::mat4 translation = glm::translate(glm::mat4(1.0f), m_Position);
	glm::mat4 rotation = glm::mat4_cast(m_Rotation);

	m_ViewMatrix = translation * rotation;

	m_ProjectionMatrix = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, 0.1f, 7.5f);
}

void CopyCamera::SetPosition(glm::vec3& position)
{
	m_Position = position;
}

void CopyCamera::SetRotation(glm::quat& rotation)
{
	m_Rotation = rotation;
}

glm::vec3& CopyCamera::GetPosition()
{
	return m_Position;
}

glm::quat& CopyCamera::GetRotation()
{
	return m_Rotation;
}
