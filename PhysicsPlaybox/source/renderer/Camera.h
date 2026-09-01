#pragma once
#include <glm/glm.hpp>

class Camera 
{
public:
	virtual glm::vec4 GetBackgroundColor() = 0;
	virtual glm::mat4& GetProjectionMatrix() = 0;
	virtual glm::mat4& GetViewMatrix() = 0;
	virtual void Update(float deltaTime) = 0;
};