#pragma once
#include <glm/glm.hpp>

class Framebuffer
{
public:
	Framebuffer(glm::vec2 size);
	~Framebuffer();

	void Setup();

	glm::vec2& GetFramebufferSize();
	void SetFramebufferSize(glm::vec2 framebufferSize);
private:
	glm::vec2 m_FramebufferSize = glm::vec2(1.0f);
	uint32_t m_Framebuffer = 0;
};