#pragma once
#include "Input.h"
#include "ViewportCamera.h"

#include "renderer/Shader.h"
#include "renderer/ImGui.h"
#include "renderer/Model.h"
#include "renderer/Grid.h"
#include "renderer/Renderer.h"

#include "Window.h"

#include <reactphysics3d/reactphysics3d.h>

class Application 
{
public:
	Application();
	~Application();

	void Run();
	bool RenderMovementGizmo(glm::mat4& viewMatrix, glm::mat4& projectionMatrix, Model& targetModel);
private:
	Window m_Window;
	Input m_Input;
	Renderer m_Renderer;
	Framebuffer m_Framebuffer;
	RenderPipeline m_TrianglePipeline;
	RenderPipeline m_GridPipeline;

	reactphysics3d::PhysicsCommon m_PhysicsCommon;
	reactphysics3d::PhysicsWorld* m_PhysicsWorld;
	reactphysics3d::PhysicsWorld::WorldSettings m_Settings;

	ViewportCamera m_Camera = ViewportCamera(m_Framebuffer);

	Shader m_ColorShader;
	Shader m_GridShader;

	Model m_Sphere;

	reactphysics3d::SphereShape* m_SphereShape;
	reactphysics3d::Transform    m_SphereColliderTransform;
	reactphysics3d::Collider*	 m_SphereCollider;

	reactphysics3d::RigidBody*  m_SphereRigidbody;

	Model m_Plane;

	reactphysics3d::BoxShape*	 m_BoxShape;
	reactphysics3d::Transform    m_PlaneColliderTransform;
	reactphysics3d::Collider*	 m_PlaneCollider;

	reactphysics3d::RigidBody* m_PlaneRigidbody;

	Grid m_Grid;

	glm::vec3 m_LightPos = glm::vec3(0.0f, 10.0f, 0.0f);

	ImGuizmo::OPERATION m_CurrentOperation = ImGuizmo::TRANSLATE;
	ImGuizmo::MODE m_CurrentMode = ImGuizmo::LOCAL;

	bool m_Running = true;
	const reactphysics3d::decimal m_Timestep = 1.0f / 60.0f;
	float m_Accumulator = 0.0f;

	float m_DeltaTime = 0.0f;
	float m_LastFrameTime = 0.0f;

};