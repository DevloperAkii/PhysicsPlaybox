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

Application::Application() : m_Window({ 1280, 720, "Physics Playbox" }), m_Framebuffer({ 1280.0f, 720.0f }), m_ShadowFramebuffer({ 1024.0f, 1024.0f }),
m_TrianglePipeline
(
	RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::LESS),
	RenderPipeline::BlendData(true, RenderPipeline::BlendFunctionFactor::SRC_ALPHA, RenderPipeline::BlendFunctionFactor::ONE_MINUS_SRC_ALPHA),
	true,
	(uint32_t)RenderPipeline::BitField::COLOR_BUFFER_BIT | (uint32_t)RenderPipeline::BitField::DEPTH_BUFFER_BIT,
	RenderPipeline::PolygonType::TRIANGLES
),
m_ShadowPipeline
(
	RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::LESS),
	RenderPipeline::BlendData(true, RenderPipeline::BlendFunctionFactor::SRC_ALPHA, RenderPipeline::BlendFunctionFactor::ONE_MINUS_SRC_ALPHA),
	true,
	(uint32_t)RenderPipeline::BitField::DEPTH_BUFFER_BIT,
	RenderPipeline::PolygonType::TRIANGLES
),
m_GridPipeline
(
	RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::LEQUAL),
	RenderPipeline::BlendData(true, RenderPipeline::BlendFunctionFactor::SRC_ALPHA, RenderPipeline::BlendFunctionFactor::ONE_MINUS_SRC_ALPHA),
	false,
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
			m_Framebuffer.SetFramebufferSize({ (float)width, (float)height });
		});
	m_Window.SetWindowCloseEvent([&]()
		{
			m_Running = false;
		});


	m_ColorShader.Load(RESOURCE_PATH"shaders/ColorShader.glsl");
	m_TextureShader.Load(RESOURCE_PATH"shaders/TextureShader.glsl");
	m_UnlitShader.Load(RESOURCE_PATH"shaders/LightCubeShader.glsl");
	m_GridShader.Load(RESOURCE_PATH"shaders/GridShader.glsl");

	m_Settings.defaultVelocitySolverNbIterations = 4;
	m_Settings.isSleepingEnabled = false;
	m_Settings.gravity = reactphysics3d::Vector3(0, -9.81, 0);
	m_PhysicsWorld = m_PhysicsCommon.createPhysicsWorld(m_Settings);

	ImGuiLayer::Init();

	//sphere 1
	m_Sphere_1.Load(RESOURCE_PATH"models/Sphere.obj");
	m_Sphere_1.Setup();
	m_Sphere_2 = m_Sphere_1;

	m_Sphere_1.SetPosition({ 0.0f, 10.0f, 0.0f });
	m_Sphere_1.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC, PhysicsShapeType::SPHERE);
	m_Sphere_1.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//sphere 2
	m_Sphere_2.SetPosition({ 0.0f, 15.0f, 0.0f });
	m_Sphere_2.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC, PhysicsShapeType::SPHERE);
	m_Sphere_2.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//plane
	m_Plane.Load(RESOURCE_PATH"models/Plane.obj");
	m_Plane.Setup();

	m_Plane.SetScale(glm::vec3(40.0f, 0.1f, 40.0f));
	m_Plane.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::STATIC, PhysicsShapeType::BOX);
	m_Plane.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//sponza
	//m_Sponza.Load(RESOURCE_PATH"models/Sponza/sponza.obj");
	m_Sponza.Setup();

	m_Sponza.SetScale(glm::vec3(0.1f));

	//box
	m_Box.Load(RESOURCE_PATH"models/Cube.obj");
	m_Box.Setup();

	m_Box.SetPosition({ 2.0f, 1.0f, 0.0f });
	m_Box.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC, PhysicsShapeType::BOX);
	m_Box.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//grid
	m_Grid.Setup();

	//light 
	m_DirectionalLightModel.Load(RESOURCE_PATH"models/Sunlight.obj");
	m_DirectionalLightModel.Setup();

	m_DirectionalLightModel.SetPosition(glm::vec3(0.0f, 10.0f, 0.0f));
	m_DirectionalLightModel.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::STATIC, PhysicsShapeType::BOX);
	m_DirectionalLightModel.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//shadow map framebuffer
	m_ShadowFramebuffer.Setup(Framebuffer::AttachmentType::DEPTH_ATTACHMENT, Framebuffer::TextureFormat::DEPTH_COMPONENT);

}

Application::~Application()
{
	m_PhysicsCommon.destroyPhysicsWorld(m_PhysicsWorld);
}

void Application::Run()
{
	while (m_Running)
	{
		ImGuiLayer::StartFrame();

		float currentTime = m_Window.GetCurrentTime();
		m_DeltaTime = currentTime - m_LastFrameTime;
		m_LastFrameTime = currentTime;

		if (!ImGuizmo::IsUsing())
		{
			m_Camera.Update(m_DeltaTime);
		}

		m_Accumulator += m_DeltaTime;

		//for (int i = 0; i < 25; i++)
		//{
		//	// Only step the physics engine when enough real time has accumulated
		//	while (m_Accumulator >= m_Timestep)
		//	{
		//		m_PhysicsWorld->update(m_Timestep);
		//		m_Accumulator -= m_Timestep;
		//	}

		//	// Get the updated position of the body
		//	m_Sphere_1.SyncFromPhysics();
		//	m_Sphere_2.SyncFromPhysics();
		//	m_Plane.SyncFromPhysics();
		//	m_Box.SyncFromPhysics();
		//	m_DirectionalLightModel.SyncFromPhysics();
		//}

		m_ShadowCamera.SetPosition(m_DirectionalLightModel.GetPosition());
		m_ShadowCamera.SetForward(m_DirectionalLightModel.GetForward());
		m_Renderer.SetDirectionalLight({ m_DirectionalLightModel.GetForward() });

		m_Renderer.SetPipeline(m_ShadowPipeline);
		m_Renderer.NewFrame(m_ShadowCamera);

		m_Renderer.Sumbit(m_Sphere_1, m_ColorShader);
		m_Renderer.Sumbit(m_Sphere_2, m_ColorShader);
		m_Renderer.Sumbit(m_Plane, m_ColorShader);
		m_Renderer.Sumbit(m_Box, m_ColorShader);
		m_Renderer.Sumbit(m_DirectionalLightModel, m_UnlitShader);

		m_Renderer.EndFrame();


		m_Renderer.SetPipeline(m_TrianglePipeline);
		m_Renderer.NewFrame(m_Camera);

		RenderMovementGizmo(m_Camera.GetViewMatrix(), m_Camera.GetProjectionMatrix(), m_DirectionalLightModel);

		m_Renderer.Sumbit(m_Sphere_1, m_ColorShader);
		m_Renderer.Sumbit(m_Sphere_2, m_ColorShader);
		m_Renderer.Sumbit(m_Plane,  m_ColorShader);
		m_Renderer.Sumbit(m_Box,  m_ColorShader);
		m_Renderer.Sumbit(m_DirectionalLightModel, m_UnlitShader);
		m_Renderer.Sumbit(m_Sponza, m_TextureShader);

		ImGui::Begin("Framedata");
		auto& io = ImGui::GetIO();
		ImGui::Text("FPS %.1f", io.Framerate);
		ImGui::Image((void*)(intptr_t)(m_ShadowFramebuffer.GetTexture()), ImVec2(200, 200));
		ImGui::End();

		m_Renderer.EndFrame();

		m_Renderer.SetPipeline(m_GridPipeline);
		m_Renderer.Sumbit(m_Grid, m_GridShader);

		m_Renderer.EndFrame();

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
			if (m_CurrentMode == ImGuizmo::LOCAL) m_CurrentMode = ImGuizmo::WORLD;
			if (m_CurrentMode == ImGuizmo::WORLD) m_CurrentMode = ImGuizmo::LOCAL;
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