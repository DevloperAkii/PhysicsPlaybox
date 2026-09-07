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

Application::Application() : m_Window({ 1280, 720, "Physics Playbox" }), m_DefaultFramebuffer({ 1280.0f, 720.0f }),
m_ShadowFramebuffer({1024.0f, 1024.0f}),
m_TrianglePipeline
(
	RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::EQUAL),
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
),
m_SkyboxPipeline
(
	RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::LEQUAL),
	RenderPipeline::BlendData(true, RenderPipeline::BlendFunctionFactor::SRC_ALPHA, RenderPipeline::BlendFunctionFactor::ONE_MINUS_SRC_ALPHA),
	RenderPipeline::CullFaceData(false, RenderPipeline::CullFace::BACK),
	(uint32_t)RenderPipeline::BitField::COLOR_BUFFER_BIT | (uint32_t)RenderPipeline::BitField::DEPTH_BUFFER_BIT,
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

	m_SkyboxShader.Load(RESOURCE_PATH"shaders/SkyboxShader.glsl");

	ImGuiLayer::Init();

	m_Settings.defaultVelocitySolverNbIterations = 8;
	m_Settings.isSleepingEnabled = false;
	m_Settings.gravity = reactphysics3d::Vector3(0, -9.81, 0);
	m_PhysicsWorld = m_PhysicsCommon.createPhysicsWorld(m_Settings);

	//plane
	m_Plane.Load(RESOURCE_PATH"models/Plane.obj");
	m_Plane.Setup();

	m_Plane.SetScale(glm::vec3(5.0f, 0.1f, 5.0f));
	m_Plane.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });
	m_Plane.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::STATIC, PhysicsShapeType::BOX);

	//walls
	m_Wall.Load(RESOURCE_PATH"models/Brick_Wall/BrickWall.obj");
	m_Wall.Setup();

	m_Wall_Front = m_Wall;
	m_Wall_Front.SetScale(glm::vec3(5.0f, 0.1f, 1.0f));
	m_Wall_Front.Rotate(-90.0f, glm::vec3(1.0f, 0.0f, 0.0f));
	m_Wall_Front.SetPosition(glm::vec3(0.0f, 1.0f, 5.0f));
	m_Wall_Front.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::STATIC, PhysicsShapeType::BOX);

	m_Wall_Back = m_Wall;
	m_Wall_Back.SetScale(glm::vec3(5.0f, 0.1f, 1.0f));
	m_Wall_Back.Rotate(90.0f, glm::vec3(1.0f, 0.0f, 0.0f));
	m_Wall_Back.SetPosition(glm::vec3(0.0f, 1.0f, -5.0f));
	m_Wall_Back.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::STATIC, PhysicsShapeType::BOX);

	m_Wall_Right = m_Wall;
	m_Wall_Right.SetScale(glm::vec3(1.0f, 0.1f, 5.0f));
	m_Wall_Right.Rotate(90.0f, glm::vec3(0.0f, 0.0f, 1.0f));
	m_Wall_Right.SetPosition(glm::vec3(5.0f, 1.0f, 0.0f));
	m_Wall_Right.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::STATIC, PhysicsShapeType::BOX);

	m_Wall_Left = m_Wall;
	m_Wall_Left.SetScale(glm::vec3(1.0f, 0.1f, 5.0f));
	m_Wall_Left.Rotate(-90.0f, glm::vec3(0.0f, 0.0f, 1.0f));
	m_Wall_Left.SetPosition(glm::vec3(-5.0f, 1.0f, 0.0f));
	m_Wall_Left.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::STATIC, PhysicsShapeType::BOX);

	//box
	m_Box.Load(RESOURCE_PATH"models/Box/Box.obj");
	m_Box.Setup();

	//skybox
	m_SkyboxCube = m_Box;
	m_SkyboxCube.UploadUniform({ UniformType::Vec3, "u_AboveHorizonColor", glm::vec3(0.10f, 0.25f, 0.65f)});
	m_SkyboxCube.UploadUniform({ UniformType::Vec3, "u_HorizonColor", glm::vec3(0.65f, 0.78f, 0.95f) });
	m_SkyboxCube.UploadUniform({ UniformType::Vec3, "u_BelowHorizonColor", glm::vec3(0.15f, 0.16f, 0.18f) });

	m_Box.SetPosition(glm::vec3(2.0f, 2.0f, 0.0f));
	m_Box.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC, PhysicsShapeType::BOX);

	//ball
	m_Ball.Load(RESOURCE_PATH"models/Sphere.obj");
	m_Ball.Setup();

	m_Ball.SetPosition({ -2.0f, 4.0f, 0.0f });
	m_Ball.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC, PhysicsShapeType::SPHERE);
	m_Ball.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//light
	m_Light.Load(RESOURCE_PATH"models/Sunlight.obj");
	m_Light.Setup();

	m_Light.SetPosition({ 0.0f, 4.0f, 0.0f });
	m_Light.Rotate(-45.0f, glm::vec3(1.0f, 0.0f, 0.0f));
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
		#pragma region timer 
		//------------------Update Time-------------------
		float currentTime = m_Window.GetCurrentTime();
		m_DeltaTime = currentTime - m_LastFrameTime;	
		m_LastFrameTime = currentTime;			
		m_Accumulator += m_DeltaTime;
		//------------------------------------------------
		#pragma endregion

		#pragma region physics
		//----------------------Physics Update-----------------------
		for (int i = 0; i < 60; i++)
		{
			// Only step the physics engine when enough real time has accumulated
			while (m_Accumulator >= m_Timestep)
			{
				m_PhysicsWorld->update(m_Timestep);
				m_Accumulator -= m_Timestep;
			}

			// Get the updated position of the body
			m_Plane.SyncFromPhysics();
			m_Ball.SyncFromPhysics();
			m_Box.SyncFromPhysics();
		}
		//-----------------------------------------------------------
		#pragma endregion

		#pragma region camera
		//------------Camera Update---------------
		m_Camera.Update(m_DeltaTime);
		m_CameraUniformBlock.ViewMatrix = m_Camera.GetViewMatrix();
		m_CameraUniformBlock.ProjectionMatrix = m_Camera.GetProjectionMatrix();
		m_GlobalCameraUniform.UploadData(GlobalUniform::GlobalSubBuffer(0 ,sizeof(CameraUniformBlock), &m_CameraUniformBlock));

		m_ShadowCamera.SetPosition(m_Light.GetForward() * 6.0f);
		m_ShadowCamera.Update(m_DeltaTime);
		//----------------------------------------
		#pragma endregion

		#pragma region light
		//------------Directional Light Update------------------------
		DirectionalLight light = { m_Light.GetForward() };
		m_GlobalLightUniform.UploadData(GlobalUniform::GlobalSubBuffer(1, sizeof(DirectionalLight), &light));
		//------------------------------------------------------------
		#pragma endregion

		#pragma region shadow pass
		//------------Start Shadow Pass-----------
		m_Renderer.SetPipeline(m_ShadowPipeline);
		m_Renderer.NewFrame(m_ShadowCamera);

		glm::mat4 lightSpaceMatrix = m_ShadowCamera.GetProjectionMatrix() * m_ShadowCamera.GetViewMatrix();

		m_Plane.UploadUniform({ UniformType::Mat4, "u_LightSpaceMatrix", lightSpaceMatrix });
		m_Box.UploadUniform({ UniformType::Mat4, "u_LightSpaceMatrix", lightSpaceMatrix });

		m_Renderer.Sumbit(m_Plane , m_DepthShader);
		m_Renderer.Sumbit(m_Box   , m_DepthShader);
		m_Renderer.Sumbit(m_Ball  , m_DepthShader);

		m_Renderer.Sumbit(m_Wall_Front , m_DepthShader);
		m_Renderer.Sumbit(m_Wall_Back  , m_DepthShader);
		m_Renderer.Sumbit(m_Wall_Right , m_DepthShader);
		m_Renderer.Sumbit(m_Wall_Left  , m_DepthShader);

		m_Renderer.EndFrame();
		//------------End Shadow Pass------------
		#pragma endregion

		#pragma region scene pass
		//------------Start Scene Pass-----------
		m_Renderer.UploadGlobalBuffer(m_GlobalCameraUniform);
		m_Renderer.UploadGlobalBuffer(m_GlobalLightUniform);

		m_Renderer.SetPipeline(m_TrianglePipeline);
		m_Renderer.NewFrame(m_Camera);

		m_Renderer.SetShadowDepthTexture(m_ShadowFramebuffer.GetTexture());

		m_Plane.UploadUniform({ UniformType::Vec3, "viewPos", m_Camera.GetPosition() });
		m_Box.UploadUniform({ UniformType::Vec3, "viewPos", m_Camera.GetPosition() });

		m_Renderer.Sumbit(m_Plane , m_ColorShadowShader);
		m_Renderer.Sumbit(m_Box   , m_TextureShadowShader);
		m_Renderer.Sumbit(m_Ball  , m_ColorShadowShader);

		m_Renderer.Sumbit(m_Wall_Front , m_TextureShader);
		m_Renderer.Sumbit(m_Wall_Back  , m_TextureShader);
		m_Renderer.Sumbit(m_Wall_Right , m_TextureShader);
		m_Renderer.Sumbit(m_Wall_Left  , m_TextureShader);
		 
		m_Renderer.Sumbit(m_Light, m_ColorShader);

		m_Renderer.SetPipeline(m_SkyboxPipeline);
		m_Renderer.Sumbit(m_SkyboxCube, m_SkyboxShader);

		m_Renderer.SetShadowDepthTexture(0);
		m_Renderer.EndFrame();
		//------------End Scene Pass------------
		#pragma endregion

		#pragma region imgui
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
		#pragma endregion

		#pragma region core systems
		//------------Core System Update------------
		m_Input.Update();
		m_Window.Update();
		//------------------------------------------
		#pragma endregion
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
		targetModel.SyncToPhysics();
	}


	return manipulating;
}
