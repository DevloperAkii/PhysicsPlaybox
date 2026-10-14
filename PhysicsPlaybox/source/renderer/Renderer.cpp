#include "Renderer.h"

#include <print>
#include <GLFW/glfw3.h>
#include <glm/gtc/type_ptr.hpp>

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

void GlobalUniform::Setup(intptr_t bufferSize)
{
	glGenBuffers(1, &Buffer); glCheckError();
	glBindBuffer(GL_UNIFORM_BUFFER, Buffer);

	// MANDATORY FIXED: Allocate the memory footprint pool once at startup!
	glBufferData(GL_UNIFORM_BUFFER, bufferSize, nullptr, GL_DYNAMIC_DRAW);
	glCheckError();

	glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void GlobalUniform::UploadData(GlobalSubBuffer buffer)
{
	for (auto& bufferData : BufferData) 
	{
		if (bufferData.Index == buffer.Index) 
		{
			bufferData.Data = buffer.Data;
			return;
		}
	}
	BufferData.push_back(buffer);
}

Renderer::Renderer()
{

}

Renderer::~Renderer()
{
	if (m_DebugLineVAO)
		glDeleteVertexArrays(1, &m_DebugLineVAO);

	if (m_DebugLineVBO)
		glDeleteBuffers(1, &m_DebugLineVBO);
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

	if (m_CurrentPipeline->CullFace.EnableCullFace) 
	{
		glCullFace((uint32_t)m_CurrentPipeline->CullFace.Face); glCheckError();
		glEnable(GL_CULL_FACE); glCheckError();	
	}
	else {glDisable(GL_CULL_FACE); glCheckError();}
}

void Renderer::UploadGlobalBuffer(GlobalUniform& globalUniform)
{
	m_GlobalUnifroms.push_back(globalUniform);
}

void Renderer::SetShadowDepthTexture(uint32_t shadowTexture)
{
	m_ShdadowMap = shadowTexture;
}

void Renderer::NewFrame(Camera& camera)
{
	if (!m_CurrentPipeline) return;

	Framebuffer& framebuffer = camera.GetFramebuffer();
	glm::vec2& framebufferSize = framebuffer.GetFramebufferSize();
	glViewport(0, 0, framebufferSize.x, framebufferSize.y); glCheckError();

	framebuffer.Bind(); glCheckError();

	glm::vec4 color = camera.GetBackgroundColor();
	glClearColor(color.r, color.g, color.b, color.a); glCheckError();

	uint32_t clearBit = 0;
	if (m_CurrentPipeline->Bit) 
	{
		clearBit = m_CurrentPipeline->Bit;
		glClear(clearBit); glCheckError();
	}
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
			cmd.Textures.push_back({ texture.TypeName, texture.TextureID });
		}

		if(m_ShdadowMap) cmd.Textures.push_back({ "u_ShadowMap", m_ShdadowMap});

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

void Renderer::SubmitDebugLines(
	const std::vector<glm::vec3>& vertices,
	Shader& shader,
	const glm::vec3& color)
{
	if (vertices.empty())
		return;

	if (m_DebugLineVAO == 0)
	{
		glGenVertexArrays(1, &m_DebugLineVAO);
		glGenBuffers(1, &m_DebugLineVBO);

		glBindVertexArray(m_DebugLineVAO);
		glBindBuffer(GL_ARRAY_BUFFER, m_DebugLineVBO);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(
			0, 3, GL_FLOAT, GL_FALSE,
			sizeof(glm::vec3), nullptr
		);

		glBindVertexArray(0);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}

	glBindBuffer(GL_ARRAY_BUFFER, m_DebugLineVBO);

	glBufferData(
		GL_ARRAY_BUFFER,
		vertices.size() * sizeof(glm::vec3),
		vertices.data(),
		GL_DYNAMIC_DRAW
	);

	glBindBuffer(GL_ARRAY_BUFFER, 0);

	RenderCommand cmd;
	cmd.VertexArray = m_DebugLineVAO;
	cmd.VertexCount = static_cast<uint32_t>(vertices.size());
	cmd.Shader = &shader;
	cmd.Lit = false;

	// The vertices are already in world space.
	cmd.Uniforms.push_back({
		UniformType::Mat4,
		"u_ModelMatrix",
		glm::mat4(1.0f)
		});

	cmd.Uniforms.push_back({
		UniformType::Vec3,
		"u_Color",
		color
		});

	m_OpaqueObjectRenderCommands.push_back(cmd);
}

void Renderer::EndFrame()
{
	if (!m_CurrentPipeline) return;

	// Upload Camera Data
	for (auto& uniform : m_GlobalUnifroms) 
	{
		GLintptr offset = 0;
		glBindBuffer(GL_UNIFORM_BUFFER, uniform.Buffer); glCheckError();

		for (auto& buffer : uniform.BufferData) 
		{
			glBindBufferBase(GL_UNIFORM_BUFFER, buffer.Index, uniform.Buffer); glCheckError();
			glBufferSubData(GL_UNIFORM_BUFFER, offset, buffer.Size, (const void*)buffer.Data); glCheckError();
			offset += buffer.Size;
		}
	}
	// Safely unbind from the active state machine target
	glBindBuffer(GL_UNIFORM_BUFFER, 0); glCheckError();
	m_GlobalUnifroms.clear();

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

	m_OpaqueObjectRenderCommands.clear();
	m_TransparentObjectRenderCommands.clear();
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

bool Renderer::RenderMovementGizmo(glm::mat4& viewMatrix, glm::mat4& projectionMatrix, GameObject& gameObject)
{
	ImGuizmo::BeginFrame();

	auto& io = ImGui::GetIO();
	ImGuizmo::SetRect(0, 0, io.DisplaySize.x, io.DisplaySize.y);

	const float* viewPtr = glm::value_ptr(viewMatrix);
	const float* projPtr = glm::value_ptr(projectionMatrix);

	// Fetch the updated model matrix reference
	float* objectPtr = glm::value_ptr(gameObject.transform.GetModelMatrix());

	// Draw the gizmo
	bool manipulating = ImGuizmo::Manipulate(
		viewPtr,
		projPtr,
		m_CurrentOperation,
		m_CurrentMode,
		objectPtr
	);

	if (ImGuizmo::IsUsing())
	{
		glm::vec3 translation;
		glm::vec3 rotationEulerDegrees; // ImGuizmo outputs degrees
		glm::vec3 scale;

		// Decompose the modified matrix pointer
		ImGuizmo::DecomposeMatrixToComponents(
			objectPtr,
			glm::value_ptr(translation),
			glm::value_ptr(rotationEulerDegrees),
			glm::value_ptr(scale)
		);

		// 1. Direct assignments for vectors
		gameObject.transform.Position = translation;
		gameObject.transform.Scale = scale;

		// 2. Convert Euler degrees to Radians, then to Quaternion
		glm::vec3 rotationEulerRadians = glm::radians(rotationEulerDegrees);
		gameObject.transform.Rotation = glm::quat(rotationEulerRadians);
		//targetModel.SyncToPhysics();

		Rigidbody* rigidbody = gameObject.GetComponent<Rigidbody>();
		if (rigidbody) 
		{
			rigidbody->SetPosition(gameObject.transform.Position);
			rigidbody->SetRotation(gameObject.transform.Rotation);	
		}

		Collider* collider = gameObject.GetComponent<Collider>();
		if (collider){collider->ReCalculateBounds();}
	}
	return manipulating;
}