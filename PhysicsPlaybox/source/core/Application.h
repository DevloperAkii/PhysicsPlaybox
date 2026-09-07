#pragma once
#include "Input.h"
#include "ViewportCamera.h"
#include "ShadowCamera.h"

#include "renderer/Shader.h"
#include "renderer/ImGui.h"
#include "renderer/Model.h"
#include "renderer/Grid.h"
#include "renderer/Renderer.h"

#include "Window.h"

#include <reactphysics3d/reactphysics3d.h>

struct CameraUniformBlock 
{
	glm::mat4 ViewMatrix;
	glm::mat4 ProjectionMatrix;
};

struct alignas(16) DirectionalLight
{
	glm::vec3 Direction;
	float positionPadding;
};

class Application
{
public:
	Application();
	~Application();

	void Run();
private:
	bool RenderMovementGizmo(glm::mat4& viewMatrix, glm::mat4& projectionMatrix, Model& targetModel);
private:
	//core
	Window		m_Window;
	Input		m_Input;
	Renderer	m_Renderer;

	reactphysics3d::PhysicsCommon m_PhysicsCommon;
	reactphysics3d::PhysicsWorld* m_PhysicsWorld;
	reactphysics3d::PhysicsWorld::WorldSettings m_Settings;

	//framebufer
	Framebuffer m_DefaultFramebuffer;
	Framebuffer m_ShadowFramebuffer;

	//pipelines
	RenderPipeline m_TrianglePipeline;
	RenderPipeline m_ShadowPipeline;
	RenderPipeline m_SkyboxPipeline;

	//cameras
	ViewportCamera m_Camera = ViewportCamera(m_DefaultFramebuffer);
	ShadowCamera m_ShadowCamera = ShadowCamera(m_ShadowFramebuffer);

	//shaders
	Shader m_TextureShader;
	Shader m_TextureShadowShader;
	Shader m_ColorShader;
	Shader m_ColorShadowShader;
	Shader m_DepthShader;
	Shader m_DepthQuadShader;
	Shader m_SkyboxShader;

	//models
	Model m_Plane;

	Model m_Wall;
	Model m_Wall_Left;
	Model m_Wall_Right;
	Model m_Wall_Front;
	Model m_Wall_Back;

	Model m_Box;
	Model m_SkyboxCube;

	Model m_Ball;
	Model m_Light;

	//global uniforms
	GlobalUniform m_GlobalCameraUniform;
	GlobalUniform m_GlobalLightUniform;

	CameraUniformBlock m_CameraUniformBlock;

	//guizmo settings
	ImGuizmo::OPERATION m_CurrentOperation = ImGuizmo::TRANSLATE;
	ImGuizmo::MODE m_CurrentMode = ImGuizmo::LOCAL;

	//application settings
	bool m_Running = true;

	float m_DeltaTime = 0.0f;
	float m_LastFrameTime = 0.0f;

	float m_Accumulator = 0.0f;
	const float m_Timestep = 1.0f / 60.0f;
};