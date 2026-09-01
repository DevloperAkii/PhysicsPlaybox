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

Application::Application() : m_Window({ 1280, 720, "Physics Playbox" }), m_Framebuffer({ 1280.0f, 720.0f }),
m_TrianglePipeline
(
	m_Framebuffer,
	RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::LESS),
	RenderPipeline::BlendData(true, RenderPipeline::BlendFunctionFactor::SRC_ALPHA, RenderPipeline::BlendFunctionFactor::ONE_MINUS_SRC_ALPHA),
	true,
	(uint32_t)RenderPipeline::BitField::COLOR_BUFFER_BIT | (uint32_t)RenderPipeline::BitField::DEPTH_BUFFER_BIT,
	RenderPipeline::PolygonType::TRIANGLES
),
m_GridPipeline
(
	m_Framebuffer,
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
	m_GridShader.Load(RESOURCE_PATH"shaders/GridShader.glsl");

	m_Settings.defaultVelocitySolverNbIterations = 4;
	m_Settings.isSleepingEnabled = false;
	m_Settings.gravity = reactphysics3d::Vector3(0, -9.81, 0);
	m_PhysicsWorld = m_PhysicsCommon.createPhysicsWorld(m_Settings);

	ImGuiLayer::Init();

	m_Sphere.Load(RESOURCE_PATH"models/Ball.obj");
	m_Sphere.Setup();

	m_Sphere.SetPosition({ 0.0f, 10.0f, 0.0f });

	reactphysics3d::Vector3 spherePosition = { m_Sphere.GetPosition().x, m_Sphere.GetPosition().y, m_Sphere.GetPosition().z };
	reactphysics3d::Quaternion sphereRotation = { m_Sphere.GetRotation().x, m_Sphere.GetRotation().y, m_Sphere.GetRotation().z, m_Sphere.GetRotation().w};

	reactphysics3d::Transform sphereTransform = reactphysics3d::Transform(spherePosition, sphereRotation);
	m_SphereRigidbody = m_PhysicsWorld->createRigidBody(sphereTransform);
	m_SphereRigidbody->setType(reactphysics3d::BodyType::DYNAMIC);

	m_SphereShape = m_PhysicsCommon.createSphereShape(1.0f);
	m_SphereColliderTransform = reactphysics3d::Transform::identity();
	m_SphereCollider = m_SphereRigidbody->addCollider(m_SphereShape, m_SphereColliderTransform);

	m_Plane.Load(RESOURCE_PATH"models/Plane.obj");
	m_Plane.Setup();

	m_Plane.SetScale(glm::vec3(5.0f));

	reactphysics3d::Vector3 planePosition = { m_Plane.GetPosition().x, m_Plane.GetPosition().y, m_Plane.GetPosition().z };
	reactphysics3d::Quaternion planeRotation = { m_Plane.GetRotation().x, m_Plane.GetRotation().y, m_Plane.GetRotation().z, m_Plane.GetRotation().w };

	reactphysics3d::Transform planeTransform = reactphysics3d::Transform(planePosition, planeRotation);
	m_PlaneRigidbody = m_PhysicsWorld->createRigidBody(planeTransform);
	m_PlaneRigidbody->setType(reactphysics3d::BodyType::STATIC);
	m_PlaneRigidbody->enableGravity(false);

	m_BoxShape = m_PhysicsCommon.createBoxShape({m_Plane.GetScale().x, 0.1f, m_Plane.GetScale().z});
	m_PlaneCollider = m_PlaneRigidbody->addCollider(m_BoxShape, m_PlaneColliderTransform);

	m_Grid.Setup();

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

		if (!ImGuizmo::IsUsing())
		{
			m_Camera.Update(0.01f);
		}

		m_Renderer.SetPipeline(m_TrianglePipeline);
		m_Renderer.NewFrame(m_Camera);

		float currentTime = m_Window.GetCurrentTime();
		m_DeltaTime = currentTime - m_LastFrameTime;
		m_LastFrameTime = currentTime;

		m_Accumulator += m_DeltaTime;

		for (int i = 0; i < 20; i++) 
		{
			// Only step the physics engine when enough real time has accumulated
			while (m_Accumulator >= m_Timestep)
			{
				m_PhysicsWorld->update(m_Timestep);
				m_Accumulator -= m_Timestep;
			}

			// Get the updated position of the body
			const reactphysics3d::Transform& sphereTransform = m_SphereRigidbody->getTransform();
			const reactphysics3d::Vector3& spherePosition = sphereTransform.getPosition();
			m_Sphere.SetPosition({ spherePosition.x, spherePosition.y, spherePosition.z });

			const reactphysics3d::Transform& planeTransform = m_PlaneRigidbody->getTransform();
			const reactphysics3d::Vector3& planePosition = planeTransform.getPosition();
			m_Plane.SetPosition({ planePosition.x, planePosition.y, planePosition.z });
		}

		if (RenderMovementGizmo(m_Camera.GetViewMatrix(), m_Camera.GetProjectionMatrix(), m_Sphere))
		{
			// 1. Update the Kinematic Body Transform (Position & Rotation)
			reactphysics3d::Vector3 newPos(m_Sphere.GetPosition().x, m_Sphere.GetPosition().y, m_Sphere.GetPosition().z);
			reactphysics3d::Quaternion newRot(m_Sphere.GetRotation().x, m_Sphere.GetRotation().y, m_Sphere.GetRotation().z, m_Sphere.GetRotation().w);
			reactphysics3d::Transform newTransform(newPos, newRot);
			m_SphereRigidbody->setTransform(newTransform);

			// 2. Update the Box Collider Size
			// Get the new scale vector from the model (modified by ImGuizmo)
			glm::vec3 currentScale = m_Sphere.GetScale();

			// Your base box shape had a thickness of 0.1f (half-extent = 0.05f).
			// Multiply the base half-extents by the new model scale.
			reactphysics3d::Vector3 newHalfExtents(
				currentScale.x,        // Assuming base model extent was 1.0
				0.05f * currentScale.y, // Maintaining a thin baseline multiplied by scale
				currentScale.z         // Assuming base model extent was 1.0
			);

			// Apply the new sizes directly to the shape
			m_SphereShape->setRadius(glm::length(currentScale) / 2.0f);
		}

		m_Sphere.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });
		m_Plane.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

		m_Renderer.Sumbit(m_Sphere, m_ColorShader);
		m_Renderer.Sumbit(m_Plane, m_ColorShader);

		ImGui::Begin("Framedata");
		auto& io = ImGui::GetIO();
		ImGui::Text("FPS %.1f", io.Framerate);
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
	return manipulating;
}

