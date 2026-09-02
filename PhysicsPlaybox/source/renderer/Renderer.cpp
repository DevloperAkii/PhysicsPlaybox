#include "Renderer.h"

#include <print>

Renderer::Renderer()
{
	glGenBuffers(1, &m_CameraBlock.CameraUniformBuffer);
	glBindBuffer(GL_UNIFORM_BUFFER, m_CameraBlock.CameraUniformBuffer);
	glBufferData(GL_UNIFORM_BUFFER, sizeof(CameraBlock::CameraMatrix), nullptr, GL_DYNAMIC_DRAW);

	glGenBuffers(1, &m_LightBlock.LightUniformBuffer);
	glBindBuffer(GL_UNIFORM_BUFFER, m_LightBlock.LightUniformBuffer);
	glBufferData(GL_UNIFORM_BUFFER, sizeof(LightBlock::LightData), nullptr, GL_DYNAMIC_DRAW);
}

Renderer::~Renderer()
{

}

void Renderer::SetPipeline(RenderPipeline& pipeline)
{
	m_CurrentPipeline = &pipeline;

	if (m_CurrentPipeline->Depth.EnableDepth)
	{
		glEnable(GL_DEPTH_TEST);
		glDepthFunc((uint32_t)m_CurrentPipeline->Depth.Function);
	}
	else
	{
		glDisable(GL_DEPTH_TEST);
	}

	if (m_CurrentPipeline->Blend.EnableBlending)
	{
		glEnable(GL_BLEND);
		glBlendFunc((uint32_t)m_CurrentPipeline->Blend.SFactor, (uint32_t)m_CurrentPipeline->Blend.FFactor);
	}
	else
	{
		glDisable(GL_BLEND);
	}

	if (m_CurrentPipeline->CullFace) glEnable(GL_CULL_FACE);
	else glDisable(GL_CULL_FACE);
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
	framebuffer.Bind();

	glm::vec2& framebufferSize = framebuffer.GetFramebufferSize();
	glViewport(0, 0, framebufferSize.x, framebufferSize.y);

	glm::vec4 color = camera.GetBackgroundColor();
	glClearColor(color.r, color.g, color.b, color.a);
	glClear((uint32_t)m_CurrentPipeline->Bit);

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

	Shader* currentShader = nullptr;

	for (auto& cmd : m_OpaqueObjectRenderCommands) 
	{
		glBindVertexArray(cmd.VertexArray);

		if (currentShader != cmd.Shader) 
		{
			currentShader = cmd.Shader;
			currentShader->Bind();

			glBindBuffer(GL_UNIFORM_BUFFER, m_CameraBlock.CameraUniformBuffer);

			glBindBufferBase(GL_UNIFORM_BUFFER, 0, m_CameraBlock.CameraUniformBuffer);
			glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(CameraBlock::CameraMatrix), &m_CameraBlock.Matrix);

			if (cmd.Lit) 
			{
				glBindBuffer(GL_UNIFORM_BUFFER, m_LightBlock.LightUniformBuffer);

				glBindBufferBase(GL_UNIFORM_BUFFER, 1, m_LightBlock.LightUniformBuffer);
				glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(LightBlock::LightData), &m_LightBlock.Lights);
				glBindBuffer(GL_UNIFORM_BUFFER, 0);
			}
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
		glActiveTexture(GL_TEXTURE0 + samplerCount);
		glBindTexture(GL_TEXTURE_2D, texture.ID);
		cmd.Shader->SetUniform({ UniformType::Int, texture.Name });
		samplerCount++;
	}

	if (cmd.IndiceCount) glDrawElements((uint32_t)m_CurrentPipeline->Polygon, cmd.IndiceCount, GL_UNSIGNED_INT, nullptr);
	else glDrawArrays((uint32_t)m_CurrentPipeline->Polygon, 0, cmd.VertexCount);

	glActiveTexture(GL_TEXTURE0);
}
