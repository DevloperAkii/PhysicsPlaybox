#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

class Transform 
{
public:
	glm::vec3 Position = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::quat Rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
	glm::vec3 Scale = glm::vec3(1.0f);

	glm::vec3 GetForwardVector() const {return Rotation * glm::vec3(0.0f, 0.0f, -1.0f);}
	glm::vec3 GetRightVector() const {return Rotation * glm::vec3(1.0f, 0.0f, 0.0f);}
	glm::vec3 GetUpVector() const {return Rotation * glm::vec3(0.0f, 1.0f, 0.0f);}

	glm::mat4& GetModelMatrix() 
	{
		glm::mat4 transformMatrix = glm::translate(glm::mat4(1.0f), Position);
		glm::mat4 rotationMatrix = glm::mat4_cast(Rotation);
		glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), Scale);

		m_ModelMatrix = transformMatrix * rotationMatrix * scaleMatrix;

		return m_ModelMatrix;
	}
private:
	glm::mat4 m_ModelMatrix = glm::mat4(1.0f);
};