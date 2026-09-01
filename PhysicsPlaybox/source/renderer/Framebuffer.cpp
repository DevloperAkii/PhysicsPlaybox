#include "Framebuffer.h"
#include <glad/glad.h>

Framebuffer::Framebuffer(glm::vec2 size) : m_FramebufferSize(size)
{
}

Framebuffer::~Framebuffer()
{
}

void Framebuffer::Setup()
{
	glGenFramebuffers(1, &m_Framebuffer);
	glBindFramebuffer(GL_FRAMEBUFFER, m_Framebuffer);
}

glm::vec2& Framebuffer::GetFramebufferSize()
{
	return m_FramebufferSize;
}

void Framebuffer::SetFramebufferSize(glm::vec2 framebufferSize)
{
	m_FramebufferSize = framebufferSize;
}
