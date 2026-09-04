#include "Framebuffer.h"
#include <glad/glad.h>
#include <print>

Framebuffer::Framebuffer(glm::vec2 size) : m_FramebufferSize(size)
{
}

Framebuffer::~Framebuffer()
{
}

void Framebuffer::Setup(AttachmentType attachment, TextureFormat format, TextureParameter param, bool disableReadAndWrite)
{
	glGenFramebuffers(1, &m_Framebuffer);
	glBindFramebuffer(GL_FRAMEBUFFER, m_Framebuffer);

	glGenTextures(1, &m_AttachedTexture);
	glBindTexture(GL_TEXTURE_2D, m_AttachedTexture);
	glTexImage2D(GL_TEXTURE_2D, 0, (uint32_t)format, (int)m_FramebufferSize.x, (int)m_FramebufferSize.y, 0, (uint32_t)format, GL_UNSIGNED_BYTE, NULL);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, (uint32_t)param);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, (uint32_t)param);

	glFramebufferTexture2D(GL_FRAMEBUFFER, (uint32_t)attachment, GL_TEXTURE_2D, m_AttachedTexture, 0);

	if (disableReadAndWrite) 
	{
		glDrawBuffer(GL_NONE);
		glReadBuffer(GL_NONE);
	}

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
		std::println("ERROR::FRAMEBUFFER:: Framebuffer is not complete!");
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Framebuffer::Bind()
{
	glBindFramebuffer(GL_FRAMEBUFFER, m_Framebuffer);
}

void Framebuffer::UnBind()
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

uint32_t& Framebuffer::GetTexture()
{
	return m_AttachedTexture;
}

glm::vec2& Framebuffer::GetFramebufferSize()
{
	return m_FramebufferSize;
}

void Framebuffer::SetFramebufferSize(glm::vec2 framebufferSize)
{
	m_FramebufferSize = framebufferSize;
}
