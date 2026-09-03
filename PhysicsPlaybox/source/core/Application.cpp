#include "Application.h"

#include <print>
#include <string>
#include <vector>
#include <fstream>

#include <GLFW/glfw3.h>
#include <glad/glad.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <imgui/imgui.h>
#include <ImGuizmo.h>

Application::Application() : m_Window({ 1280, 720, "Physics Playbox" }), m_DefaultFramebuffer({ 1280.0f, 720.0f }), m_ShadowFramebuffer({ 1080.0f, 1080.0f }),
m_TrianglePipeline
(
	RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::LESS),
	RenderPipeline::BlendData(true, RenderPipeline::BlendFunctionFactor::SRC_ALPHA, RenderPipeline::BlendFunctionFactor::ONE_MINUS_SRC_ALPHA),
	true,
	(uint32_t)RenderPipeline::BitField::DEPTH_BUFFER_BIT | (uint32_t)RenderPipeline::BitField::COLOR_BUFFER_BIT,
	RenderPipeline::PolygonType::TRIANGLES
),
m_ShadowPipeline
(
	RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::LESS),
	RenderPipeline::BlendData(true, RenderPipeline::BlendFunctionFactor::SRC_ALPHA, RenderPipeline::BlendFunctionFactor::ONE_MINUS_SRC_ALPHA),
	true,
	(uint32_t)RenderPipeline::BitField::DEPTH_BUFFER_BIT,
	RenderPipeline::PolygonType::TRIANGLES
)
{
	m_Window.SetWindowKeyEvent([&](int key, int scancode, int action, int mods)
		{
			m_Input.KeyboardInputCallback(key, scancode, action, mods);
		});
	m_Window.SetWindowMouseButtonEvent([&](int button, int action, int mods)
		{
			m_Input.MouseButtonCallback(button, action, mods);
		});
	m_Window.SetWindowMousePositionEvent([&](double xpos, double ypos)
		{
			m_Input.MousePositionCallback(xpos, ypos);
		});
	m_Window.SetWindowScrollEvent([&](double xoffset, double yoffset)
		{
			m_Input.MouseScrollCallback(xoffset, yoffset);
		});
	m_Window.SetWindowResizeEvent([&](int width, int height)
		{
			m_DefaultFramebuffer.SetFramebufferSize({ (float)width, (float)height });
		});
	m_Window.SetWindowCloseEvent([&]()
		{
			m_Running = false;
		});

	m_TextureShader.Load(RESOURCE_PATH"shaders/TextureShader.glsl");
	m_ColorShader.Load(RESOURCE_PATH"shaders/ColorShader.glsl");
	m_DepthShader.Load(RESOURCE_PATH"shaders/DepthShader.glsl");
	m_DepthQuadShader.Load(RESOURCE_PATH"shaders/DepthQuadShader.glsl");

	ImGuiLayer::Init();

	//plane
	m_Plane.Load(RESOURCE_PATH"models/Plane.obj");
	m_Plane.Setup();

	m_Plane.SetScale(glm::vec3(10.0f));
	m_Plane.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//box
	m_Box.Load(RESOURCE_PATH"models/Box/Cube.obj");
	m_Box.Setup();

	m_Box.SetPosition({ 0.0f, 1.0f, 0.0f });

	//light
	m_Light.Load(RESOURCE_PATH"models/Sunlight.obj");
	m_Light.Setup();

	m_Light.SetPosition({ 0.0f, 6.0f, 0.0f });
	m_Light.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	m_ShadowFramebuffer.Setup(Framebuffer::AttachmentType::DEPTH_ATTACHMENT, Framebuffer::TextureFormat::DEPTH_COMPONENT);

	//quad
	std::vector<float> normalizeQuadVertices = 
	{
		// positions   // texCoords
		-1.0f,  1.0f,  0.0f, 1.0f,
		-1.0f, -1.0f,  0.0f, 0.0f,
		 1.0f, -1.0f,  1.0f, 0.0f,
		 1.0f,  1.0f,  1.0f, 1.0f
	};

	std::vector<uint32_t> normalizeQuadIndices =
	{
		0, 1, 2,
		0, 2, 3 
	};

	glGenVertexArrays(1, &m_NormalizedQuad.VertexArray);
	glBindVertexArray(m_NormalizedQuad.VertexArray);

	uint32_t sphereVertexObject = 0;

	glGenBuffers(1, &sphereVertexObject);
	glBindBuffer(GL_ARRAY_BUFFER, sphereVertexObject);

	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * normalizeQuadVertices.size(), normalizeQuadVertices.data(), GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 4, (const void*)0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 4, (const void*)(sizeof(float) * 2));

	uint32_t sphereIndicesObject = 0;
	glGenBuffers(1, &sphereIndicesObject);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, sphereIndicesObject);

	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(uint32_t) * normalizeQuadIndices.size(), normalizeQuadIndices.data(), GL_STATIC_DRAW);

	glBindVertexArray(0);

	m_NormalizedQuad.VertexCount = (uint32_t)normalizeQuadVertices.size();
	m_NormalizedQuad.IndiceCount = (uint32_t)normalizeQuadIndices.size();

	m_NormalizedQuad.Shader = &m_DepthQuadShader;
	m_NormalizedQuad.Lit = false;

	m_NormalizedQuad.Textures.push_back({ "depthMap", m_ShadowFramebuffer.GetTexture() });
}

Application::~Application()
{

}

void Application::Run()
{
	while (m_Running)
	{
		float currentTime = m_Window.GetCurrentTime();
		m_DeltaTime = currentTime - m_LastFrameTime;
		m_LastFrameTime = currentTime;

		if (!ImGuizmo::IsUsing())
		{
			m_Camera.Update(m_DeltaTime);
			m_ShadowCamera.Update(m_DeltaTime);
		}

		m_ShadowCamera.SetPosition(m_Light.GetPosition());
		m_ShadowCamera.SetRotation(m_Light.GetRotation());

		m_Renderer.SetDirectionalLight({ glm::normalize(m_Light.GetForward()) });

		glm::mat4 lightProjection, lightView;
		glm::mat4 lightSpaceMatrix;
		glm::vec3 lightPos(-2.0f, 4.0f, -1.0f);
		float near_plane = 1.0f, far_plane = 7.5f;
		lightProjection = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, near_plane, far_plane);
		lightView = glm::lookAt(lightPos, glm::vec3(0.0f), glm::vec3(0.0, 1.0, 0.0));
		lightSpaceMatrix = lightProjection * lightView;

		m_Box.UploadUniform({ UniformType::Mat4, "lightSpaceMatrix" , lightSpaceMatrix });
		m_Plane.UploadUniform({ UniformType::Mat4, "lightSpaceMatrix" , lightSpaceMatrix });

		//shadow pass
		m_Renderer.NewFrame(m_ShadowCamera);
		m_Renderer.SetPipeline(m_ShadowPipeline);

		m_Renderer.Sumbit(m_Plane , m_DepthShader);

		m_Box.SetPosition({ 0.0f,  2.5f,  0.0f });
		m_Renderer.Sumbit(m_Box, m_DepthShader);

		m_Renderer.EndFrame();

		//scene pass
		m_Renderer.NewFrame(m_Camera);
		m_Renderer.SetPipeline(m_TrianglePipeline);

		m_NormalizedQuad.Uniforms.push_back({ UniformType::Float, "near_plane", near_plane });
		m_NormalizedQuad.Uniforms.push_back({ UniformType::Float, "far_plane", far_plane });

		m_Renderer.Sumbit(m_NormalizedQuad);

		m_Renderer.EndFrame();
		m_NormalizedQuad.Uniforms.clear();

		ImGuiLayer::StartFrame();

		//RenderMovementGizmo(m_Camera.GetViewMatrix(), m_Camera.GetProjectionMatrix(), m_Light);
		
		ImGui::Begin("Framedata");
		auto& io = ImGui::GetIO();
		ImGui::Text("FPS %.1f", io.Framerate);
		//ImGui::Image((void*)(intptr_t)m_ShadowFramebuffer.GetTexture(), ImVec2(256, 256));
		ImGui::End();

		ImGuiLayer::EndFrame();

		m_Input.Update();
		m_Window.Update();
	}
}

bool Application::RenderMovementGizmo(glm::mat4& viewMatrix, glm::mat4& projectionMatrix, Model& targetModel)
{
	ImGuizmo::BeginFrame();

	auto& io = ImGui::GetIO();
	ImGuizmo::SetRect(0, 0, io.DisplaySize.x, io.DisplaySize.y);

	const float* viewPtr = glm::value_ptr(viewMatrix);
	const float* projPtr = glm::value_ptr(projectionMatrix);

	// Fetch the updated model matrix reference
	glm::mat4& modelMatrix = targetModel.GetModelMatrix();
	float* objectPtr = glm::value_ptr(modelMatrix);

	if (!m_Camera.IsMoving()) 
	{
		if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_W)) m_CurrentOperation = ImGuizmo::TRANSLATE;
		if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_E)) m_CurrentOperation = ImGuizmo::ROTATE;
		if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_R)) m_CurrentOperation = ImGuizmo::SCALE;

		if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_X))
		{
			switch (m_CurrentMode) 
			{
				case ImGuizmo::LOCAL:
					m_CurrentMode = ImGuizmo::WORLD;
					break;
				case ImGuizmo::WORLD:
					m_CurrentMode = ImGuizmo::LOCAL;
					break;
			}
		}
	}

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
		targetModel.SetPosition(translation);
		targetModel.SetScale(scale);

		// 2. Convert Euler degrees to Radians, then to Quaternion
		glm::vec3 rotationEulerRadians = glm::radians(rotationEulerDegrees);
		targetModel.SetRotation(glm::quat(rotationEulerRadians));
	}

	targetModel.SyncToPhysics();

	return manipulating;
}
