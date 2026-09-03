#pragma once
#include "Input.h"
#include "ViewportCamera.h"
#include "CopyCamera.h"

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
	Window		m_Window;
	Input		m_Input;
	Renderer	m_Renderer;
	

	Framebuffer m_DefaultFramebuffer;
	Framebuffer m_ShadowFramebuffer;


	RenderPipeline m_TrianglePipeline;
	RenderPipeline m_ShadowPipeline;


	ViewportCamera m_Camera = ViewportCamera(m_DefaultFramebuffer);
	CopyCamera m_ShadowCamera = CopyCamera(m_ShadowFramebuffer);


	Shader m_TextureShader;
	Shader m_TextureShadowShader;
	Shader m_ColorShader;
	Shader m_ColorShadowShader;
	Shader m_DepthShader;
	Shader m_DepthQuadShader;


	Model m_Plane;
	Model m_Box;
	Model m_Light;


	RenderCommand m_NormalizedQuad;

	ImGuizmo::OPERATION m_CurrentOperation = ImGuizmo::TRANSLATE;
	ImGuizmo::MODE m_CurrentMode = ImGuizmo::LOCAL;

	bool m_Running = true;

	float m_DeltaTime = 0.0f;
	float m_LastFrameTime = 0.0f;

};