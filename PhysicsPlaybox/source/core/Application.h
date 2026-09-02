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
private:
	bool RenderMovementGizmo(glm::mat4& viewMatrix, glm::mat4& projectionMatrix, Model& targetModel);
private:
	Window m_Window;
	Input m_Input;
	Renderer m_Renderer;
	Framebuffer m_Framebuffer;
	Framebuffer m_ShadowFramebuffer;

	RenderPipeline m_TrianglePipeline;
	RenderPipeline m_ShadowPipeline;
	RenderPipeline m_GridPipeline;

	reactphysics3d::PhysicsCommon m_PhysicsCommon;
	reactphysics3d::PhysicsWorld* m_PhysicsWorld;
	reactphysics3d::PhysicsWorld::WorldSettings m_Settings;

	ViewportCamera m_Camera = ViewportCamera(m_Framebuffer);
	ViewportCamera m_ShadowCamera = ViewportCamera(m_ShadowFramebuffer);

	Shader m_ColorShader;
	Shader m_TextureShader;
	Shader m_UnlitShader;
	Shader m_GridShader;

	Model m_Sphere_1;
	Model m_Sphere_2;
	Model m_Plane;
	Model m_Sponza;
	Model m_Box;
	Model m_DirectionalLightModel;

	Grid m_Grid;

	ImGuizmo::OPERATION m_CurrentOperation = ImGuizmo::TRANSLATE;
	ImGuizmo::MODE m_CurrentMode = ImGuizmo::WORLD;

	bool m_Running = true;
	const reactphysics3d::decimal m_Timestep = 1.0f / 60.0f;
	float m_Accumulator = 0.0f;

	float m_DeltaTime = 0.0f;
	float m_LastFrameTime = 0.0f;

};