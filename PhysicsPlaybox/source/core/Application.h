#pragma once

#include <print>
#include <string>
#include <vector>
#include <fstream>
#include <thread>
#include <future>

#include <GLFW/glfw3.h>
#include <glad/glad.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <imgui/imgui.h>
#include <ImGuizmo.h>


#include "Input.h"
#include "ViewportCamera.h"
#include "ShadowCamera.h"

#include "renderer/ImGui.h"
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
	void PhysicsUpdate();
private:
	//core
	Window		m_Window;
	Input		m_Input;
	Renderer	m_Renderer;

	Framebuffer m_DefaultFramebuffer;
	GameScene m_GameScene;

	//application settings
	std::atomic<bool> m_Running = true;

	float m_DeltaTime = 0.0f;
	float m_LastFrameTime = 0.0f;

	std::atomic<float> m_Accumulator = 0.0f;
	const float m_Timestep = 1.0f / 60.0f;

	std::future<void> m_PhysicsThread;;
};