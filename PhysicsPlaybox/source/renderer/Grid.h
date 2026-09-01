#pragma once
#include "Shader.h"
#include "core/ViewportCamera.h"

#include <glad/glad.h>
#include <vector>

class Grid 
{
public:
	Grid()
	{

	}
	~Grid()
	{

	}

	void Setup() 
	{
		glGenVertexArrays(1, &m_QuadVAO);
		glBindVertexArray(m_QuadVAO);

		uint32_t vbo = 0, ebo = 0;
		glGenBuffers(1, &vbo);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);

		glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * m_QuadVertices.size(), m_QuadVertices.data(), GL_STATIC_DRAW);
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (const void*)0);

		glGenBuffers(1, &ebo);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(uint32_t) * m_QuadIndices.size(), m_QuadIndices.data(), GL_STATIC_DRAW);

		glBindVertexArray(0);
	}

	void Draw(ViewportCamera& camera)
	{
		// 1. Temporarily disable Culling so vertex winding direction doesn't matter
		glDisable(GL_CULL_FACE);

		glDepthFunc(GL_LEQUAL); // Allows depth values equal to the clear buffer to pass

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glBindVertexArray(m_QuadVAO);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

		// Restore original configurations to protect rest of engine scene
		glDisable(GL_BLEND);
		glDepthFunc(GL_LESS);
	}

private:
	uint32_t m_QuadVAO = 0;

	friend class Renderer;

	std::vector<glm::vec3> m_QuadVertices =
	{
		glm::vec3(-1.0f, -1.0f, 0.0f),
		glm::vec3(-1.0f,  1.0f, 0.0f),
		glm::vec3( 1.0f,  1.0f, 0.0f), 
		glm::vec3( 1.0f, -1.0f, 0.0f), 
	};

	std::vector<uint32_t> m_QuadIndices =
	{
		0, 1, 2,
		0, 2, 3,
	};
};