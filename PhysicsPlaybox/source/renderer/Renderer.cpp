#include "Renderer.h"

#include <print>
#include <GLFW/glfw3.h>

uint32_t glCheckError_(const char* file, int line)
{
	GLenum errorCode;
	while ((errorCode = glGetError()) != GL_NO_ERROR)
	{
		std::string error;
		switch (errorCode)
		{
		case GL_INVALID_ENUM:                  error = "INVALID_ENUM"; break;
		case GL_INVALID_VALUE:                 error = "INVALID_VALUE"; break;
		case GL_INVALID_OPERATION:             error = "INVALID_OPERATION"; break;
		case GL_STACK_OVERFLOW:                error = "STACK_OVERFLOW"; break;
		case GL_STACK_UNDERFLOW:               error = "STACK_UNDERFLOW"; break;
		case GL_OUT_OF_MEMORY:                 error = "OUT_OF_MEMORY"; break;
		case GL_INVALID_FRAMEBUFFER_OPERATION: error = "INVALID_FRAMEBUFFER_OPERATION"; break;
		}
		std::println("{} | {} | {}", error, file, line);
	}
	return errorCode;
}
#define glCheckError() glCheckError_(__FILE__, __LINE__) 

Renderer::Renderer()
{
	glGenBuffers(1, &m_CameraBlock.CameraUniformBuffer); glCheckError();
	glBindBuffer(GL_UNIFORM_BUFFER, m_CameraBlock.CameraUniformBuffer); glCheckError();
	glBufferData(GL_UNIFORM_BUFFER, sizeof(CameraBlock::CameraMatrix), nullptr, GL_DYNAMIC_DRAW); glCheckError();

	glGenBuffers(1, &m_LightBlock.LightUniformBuffer); glCheckError();
	glBindBuffer(GL_UNIFORM_BUFFER, m_LightBlock.LightUniformBuffer); glCheckError();
	glBufferData(GL_UNIFORM_BUFFER, sizeof(LightBlock::LightData), nullptr, GL_DYNAMIC_DRAW); glCheckError();
}

Renderer::~Renderer()
{

}

void Renderer::SetPipeline(RenderPipeline& pipeline)
{
	if(m_CurrentPipeline == &pipeline) return;

	m_CurrentPipeline = &pipeline;
	if (m_CurrentPipeline->Depth.EnableDepth)
	{
		glEnable(GL_DEPTH_TEST); glCheckError();
		glDepthFunc((uint32_t)m_CurrentPipeline->Depth.Function); glCheckError();
	}
	else
	{
		glDisable(GL_DEPTH_TEST); glCheckError();
	}

	if (m_CurrentPipeline->Blend.EnableBlending)
	{
		glEnable(GL_BLEND); glCheckError();
		glBlendFunc((uint32_t)m_CurrentPipeline->Blend.SFactor, (uint32_t)m_CurrentPipeline->Blend.FFactor); glCheckError();
	}
	else
	{
		glDisable(GL_BLEND); glCheckError();
	}

	if (m_CurrentPipeline->CullFace) {glEnable(GL_CULL_FACE); glCheckError();	}
	else {glDisable(GL_CULL_FACE); glCheckError();}
}

void Renderer::SetDirectionalLight(DirectionalLight light)
{
	m_LightBlock.Lights.DirectionalLight = light;
}

void Renderer::NewFrame(Camera& camera)
{
	if (!m_CurrentPipeline) return;

	m_CameraBlock.Matrix.ProjectionMatrix = camera.GetProjectionMatrix();
	m_CameraBlock.Matrix.ViewMatrix = camera.GetViewMatrix();

	Framebuffer& framebuffer = camera.GetFramebuffer();
	glm::vec2& framebufferSize = framebuffer.GetFramebufferSize();
	glViewport(0, 0, framebufferSize.x, framebufferSize.y); glCheckError();

	framebuffer.Bind();

	glm::vec4 color = camera.GetBackgroundColor();
	glClearColor(color.r, color.g, color.b, color.a); glCheckError();
	glClear((uint32_t)m_CurrentPipeline->Bit); glCheckError();

	m_OpaqueObjectRenderCommands.clear();
	m_TransparentObjectRenderCommands.clear();
}

void Renderer::Sumbit(Model& model, Shader& shader)
{
	for (auto& mesh : model.Meshes) 
	{
		RenderCommand cmd;
		cmd.VertexArray = mesh.VertexArray;
		cmd.VertexCount = (uint32_t)mesh.Vertices.size();
		cmd.IndiceCount = (uint32_t)mesh.Indices.size();
		cmd.Shader = &shader;

		MeshMaterial& mat = model.GetMaterial(mesh.MaterialIndex);

		for (auto& texture : mat.Textures) 
		{
			std::string name = "u_Diffuse";
			cmd.Textures.push_back({ name, texture.TextureID });
		}

		model.UploadUniform({ UniformType::Mat4, "u_ModelMatrix", model.GetModelMatrix() });

		cmd.Uniforms = model.GetUniforms();
		cmd.Lit = true;
		m_OpaqueObjectRenderCommands.push_back(cmd);
	}
}

void Renderer::Sumbit(Grid& grid, Shader& shader)
{
	RenderCommand cmd;

	cmd.VertexArray = grid.m_QuadVAO;
	cmd.VertexCount = (uint32_t)grid.m_QuadVertices.size();
	cmd.IndiceCount = (uint32_t)grid.m_QuadIndices.size();
	cmd.Shader = &shader;

	cmd.Lit = false;
	m_OpaqueObjectRenderCommands.push_back(cmd);
}

void Renderer::Sumbit(RenderCommand& command)
{
	m_OpaqueObjectRenderCommands.push_back(command);
}


void Renderer::EndFrame()
{
	if (!m_CurrentPipeline) return;

	// Upload Camera Data
	glBindBuffer(GL_UNIFORM_BUFFER, m_CameraBlock.CameraUniformBuffer); glCheckError();
	glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(CameraBlock::CameraMatrix), &m_CameraBlock.Matrix); glCheckError();
	glBindBufferBase(GL_UNIFORM_BUFFER, 0, m_CameraBlock.CameraUniformBuffer); glCheckError();

	// Upload Light Data 
	glBindBuffer(GL_UNIFORM_BUFFER, m_LightBlock.LightUniformBuffer); glCheckError();
	glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(LightBlock::LightData), &m_LightBlock.Lights); glCheckError();
	glBindBufferBase(GL_UNIFORM_BUFFER, 1, m_LightBlock.LightUniformBuffer); glCheckError();

	// Safely unbind from the active state machine target
	glBindBuffer(GL_UNIFORM_BUFFER, 0); glCheckError();

	Shader* currentShader = nullptr;

	for (auto& cmd : m_OpaqueObjectRenderCommands) 
	{
		glBindVertexArray(cmd.VertexArray); glCheckError();

		if (currentShader != cmd.Shader) 
		{
			currentShader = cmd.Shader;
			currentShader->Bind();
		}
		DrawCommand(cmd);
	}
}

void Renderer::DrawCommand(RenderCommand cmd)
{
	for (auto& uniform : cmd.Uniforms) cmd.Shader->SetUniform(uniform);

	uint32_t samplerCount = 0;
	for (auto& texture : cmd.Textures)
	{
		glActiveTexture(GL_TEXTURE0 + samplerCount); glCheckError();
		glBindTexture(GL_TEXTURE_2D, texture.ID); glCheckError();
		cmd.Shader->SetUniform({ UniformType::Int, texture.Name, (int)samplerCount });
		samplerCount++;
	}

	if (cmd.IndiceCount) 
	{
		glDrawElements((uint32_t)m_CurrentPipeline->Polygon, cmd.IndiceCount, GL_UNSIGNED_INT, nullptr);
		glCheckError();
	}
	else 
	{
		glDrawArrays((uint32_t)m_CurrentPipeline->Polygon, 0, cmd.VertexCount);
		glCheckError();
	}

	glActiveTexture(GL_TEXTURE0); glCheckError();
}
