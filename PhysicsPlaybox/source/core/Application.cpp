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

Application::Application() : m_Window({ 1280, 720, "Physics Playbox" }), m_DefaultFramebuffer({ 1280.0f, 720.0f }), m_ShadowFramebuffer({2048.0f, 2048.0f}),
m_TrianglePipeline
(
	RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::LESS),
	RenderPipeline::BlendData(true, RenderPipeline::BlendFunctionFactor::SRC_ALPHA, RenderPipeline::BlendFunctionFactor::ONE_MINUS_SRC_ALPHA),
	RenderPipeline::CullFaceData(true, RenderPipeline::CullFace::BACK),
	(uint32_t)RenderPipeline::BitField::COLOR_BUFFER_BIT | (uint32_t)RenderPipeline::BitField::DEPTH_BUFFER_BIT,
	RenderPipeline::PolygonType::TRIANGLES
),
m_ShadowPipeline
(
	RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::LESS),
	RenderPipeline::BlendData(false, RenderPipeline::BlendFunctionFactor::SRC_ALPHA, RenderPipeline::BlendFunctionFactor::ONE_MINUS_SRC_ALPHA),
	RenderPipeline::CullFaceData(true, RenderPipeline::CullFace::FRONT),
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

	m_TextureShadowShader.Load(RESOURCE_PATH"shaders/TextureShadowShader.glsl");
	m_ColorShadowShader.Load(RESOURCE_PATH"shaders/ColorShadowShader.glsl");

	m_DepthShader.Load(RESOURCE_PATH"shaders/DepthShader.glsl");
	m_DepthQuadShader.Load(RESOURCE_PATH"shaders/DepthQuadShader.glsl");

	ImGuiLayer::Init();

	//plane
	m_Plane.Load(RESOURCE_PATH"models/Plane.obj");
	m_Plane.Setup();

	m_Plane.SetScale(glm::vec3(10.0f));
	m_Plane.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//box 1
	m_Box.Load(RESOURCE_PATH"models/Box/Cube.obj");
	m_Box.Setup();

	m_Box.SetPosition({ 0.0, 1.0f, 2.0f });

	//box 2
	m_Ball.Load(RESOURCE_PATH"models/Sphere.obj");
	m_Ball.Setup();

	m_Ball.SetPosition({ 0.0f, 2.5f, 0.0f });
	m_Ball.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//light
	m_Light.Load(RESOURCE_PATH"models/Sunlight.obj");
	m_Light.Setup();

	m_Light.SetPosition({ -2.0f, 4.0f, -1.0f });
	m_ShadowCamera.SetPosition(m_Light.GetPosition());
	m_Light.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//global uniforms setup
	m_GlobalCameraUniform.Setup(sizeof(CameraUniformBlock));

	m_CameraUniformBlock.ViewMatrix = m_Camera.GetViewMatrix();
	m_CameraUniformBlock.ProjectionMatrix = m_Camera.GetProjectionMatrix();
	m_GlobalCameraUniform.UploadData(GlobalUniform::GlobalSubBuffer(0, sizeof(CameraUniformBlock), &m_CameraUniformBlock));

	m_GlobalLightUniform.Setup(sizeof(DirectionalLight));
	DirectionalLight light = { m_Light.GetPosition() };
	m_GlobalLightUniform.UploadData(GlobalUniform::GlobalSubBuffer(1, sizeof(DirectionalLight), &light));

	//shadow framebuffer
	m_ShadowFramebuffer.Setup(Framebuffer::AttachmentType::DEPTH_ATTACHMENT, Framebuffer::TextureFormat::DEPTH_COMPONENT,
		Framebuffer::TextureParameter::CLAMP_TO_BORDER, true);
}

Application::~Application()
{

}

void Application::Run()
{
	while (m_Running)
	{
		//------------Update Delta Time-------------------------
		float currentTime = m_Window.GetCurrentTime();
		m_DeltaTime = currentTime - m_LastFrameTime;	
		m_LastFrameTime = currentTime;				  
		//------------------------------------------------------


		//------------Camera Update---------------
		m_Camera.Update(m_DeltaTime);
		m_CameraUniformBlock.ViewMatrix = m_Camera.GetViewMatrix();
		m_CameraUniformBlock.ProjectionMatrix = m_Camera.GetProjectionMatrix();
		m_GlobalCameraUniform.UploadData(GlobalUniform::GlobalSubBuffer(0 ,sizeof(CameraUniformBlock), &m_CameraUniformBlock));

		m_ShadowCamera.SetPosition(m_Light.GetForward() * 50.0f);
		m_ShadowCamera.Update(m_DeltaTime);
		//----------------------------------------


		//------------Directional Light Update------------------------
		DirectionalLight light = { m_Light.GetPosition() };
		m_GlobalLightUniform.UploadData(GlobalUniform::GlobalSubBuffer(1, sizeof(DirectionalLight), &light));
		//------------------------------------------------------------


		//------------Start Shadow Pass-----------
		m_Renderer.SetPipeline(m_ShadowPipeline);
		m_Renderer.NewFrame(m_ShadowCamera);

		glm::mat4 lightSpaceMatrix = m_ShadowCamera.GetProjectionMatrix() * m_ShadowCamera.GetViewMatrix();

		m_Plane.UploadUniform({ UniformType::Mat4, "u_LightSpaceMatrix", lightSpaceMatrix });
		m_Box.UploadUniform({ UniformType::Mat4, "u_LightSpaceMatrix", lightSpaceMatrix });

		m_Renderer.Sumbit(m_Plane , m_DepthShader);

		m_Box.SetPosition(glm::vec3( 0.0f, 1.0f, 2.5f));
		m_Renderer.Sumbit(m_Box   , m_DepthShader);

		m_Box.SetPosition(glm::vec3( 0.0f, 1.0f,-2.5f));
		m_Renderer.Sumbit(m_Box   , m_DepthShader);

		m_Box.SetPosition(glm::vec3( 2.5f, 1.0f, 0.0f));
		m_Box.SetScale(glm::vec3(1.0f, 1.5f, 2.0f));
		m_Renderer.Sumbit(m_Box   , m_DepthShader);

		m_Box.SetPosition(glm::vec3(-2.5f, 2.0f, 0.0f));
		m_Box.SetScale(glm::vec3(1.0f, 1.0f, 1.0f));
		m_Renderer.Sumbit(m_Box   , m_DepthShader);

		m_Renderer.EndFrame();
		//------------End Shadow Pass------------


		//------------Start Scene Pass-----------
		m_Renderer.UploadGlobalBuffer(m_GlobalCameraUniform);
		//m_Renderer.UploadGlobalBuffer(m_GlobalLightUniform);

		m_Renderer.SetPipeline(m_TrianglePipeline);
		m_Renderer.NewFrame(m_Camera);

		m_Renderer.SetShadowDepthTexture(m_ShadowFramebuffer.GetTexture());

		m_Plane.UploadUniform({ UniformType::Vec3, "lightDirection", m_Light.GetForward() });
		m_Plane.UploadUniform({ UniformType::Vec3, "viewPos", m_Camera.GetCameraPosition() });

		m_Box.UploadUniform({ UniformType::Vec3, "lightDirection", m_Light.GetForward() });
		m_Box.UploadUniform({ UniformType::Vec3, "viewPos", m_Camera.GetCameraPosition() });

		m_Renderer.Sumbit(m_Plane, m_ColorShadowShader);

		m_Box.SetPosition(glm::vec3( 0.0f, 1.0f, 2.5f));
		m_Renderer.Sumbit(m_Box  , m_TextureShadowShader);

		m_Box.SetPosition(glm::vec3( 0.0f, 1.0f,-2.5f));
		m_Renderer.Sumbit(m_Box, m_TextureShadowShader);

		m_Box.SetPosition(glm::vec3( 2.5f, 1.5f, 0.0f));
		m_Box.SetScale(glm::vec3(1.0f, 1.5f, 2.0f));
		m_Renderer.Sumbit(m_Box, m_TextureShadowShader);

		m_Box.SetPosition(glm::vec3(-2.5f, 2.0f, 0.0f));
		m_Box.SetScale(glm::vec3( 1.0f, 1.0f, 1.0f));
		m_Renderer.Sumbit(m_Box, m_TextureShadowShader);

		m_Renderer.Sumbit(m_Light, m_ColorShader);

		m_Renderer.SetShadowDepthTexture(0);
		m_Renderer.EndFrame();
		//------------End Scene Pass------------


		//------------Start Imgui Pass------------
		ImGuiLayer::StartFrame();
		//------------Render ImGuizmo------------
		RenderMovementGizmo(m_Camera.GetViewMatrix(), m_Camera.GetProjectionMatrix(), m_Light);
		//---------------------------------------

		//------------Render ImGui Inspector------------
		ImGui::Begin("Inspector");
		auto& io = ImGui::GetIO();
		ImGui::Text("FPS %.1f", io.Framerate);
		glBindTexture(GL_TEXTURE_2D, m_ShadowFramebuffer.GetTexture());
		// Direct the single red depth channel to populate the Red, Green, and Blue outputs simultaneously
		GLint swizzleMask[] = { GL_RED, GL_RED, GL_RED, GL_ONE };
		glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzleMask);
		ImGui::Image((void*)(intptr_t)m_ShadowFramebuffer.GetTexture(), ImVec2(200.0f, 200.0f));
		ImGui::End();
		//----------------------------------------------

		ImGuiLayer::EndFrame();
		//------------End Imgui Pass-------------


		//------------Core System Update------------
		m_Input.Update();
		m_Window.Update();
		//------------------------------------------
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
