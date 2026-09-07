#pragma once
#include "Input.h"
#include "ViewportCamera.h"
#include "ShadowCamera.h"

#include "renderer/Shader.h"
#include "renderer/ImGui.h"
#include "renderer/Model.h"
#include "renderer/Grid.h"
#include "renderer/Renderer.h"
#include "game/GameScene.h"

#include "Window.h"

#include <reactphysics3d/reactphysics3d.h>

class Application
{
public:
	Application();
	~Application();

	void Run();
private:
	//core
	Window		m_Window;
	Input		m_Input;
	Renderer	m_Renderer;

	Framebuffer m_DefaultFramebuffer;
	GameScene m_GameScene = GameScene(m_DefaultFramebuffer);

	//application settings
	bool m_Running = true;

	float m_DeltaTime = 0.0f;
	float m_LastFrameTime = 0.0f;

	float m_Accumulator = 0.0f;
	const float m_Timestep = 1.0f / 60.0f;
};