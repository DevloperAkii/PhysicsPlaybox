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

Application::Application() : 
	m_Window({ 1280, 720, "Physics Playbox" }),
	m_DefaultFramebuffer({ 1280.0f, 720.0f }),
	m_GameScene(m_Renderer, m_DefaultFramebuffer)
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

	ImGuiLayer::Init();
}

Application::~Application()
{

}

void Application::Run()
{
	while (m_Running)
	{
		//------------------Update Time-------------------
		float currentTime = m_Window.GetCurrentTime();
		m_DeltaTime = currentTime - m_LastFrameTime;	
		m_LastFrameTime = currentTime;			
		m_Accumulator += m_DeltaTime;
		//------------------------------------------------
		
		//----------------------Physics Update-----------------------
		while (m_Accumulator >= m_Timestep)
		{
			m_GameScene.PhysicsUpdate(m_Timestep);
			m_Accumulator -= m_Timestep;
		}
		//-----------------------------------------------------------

		m_GameScene.Update(m_DeltaTime);
		m_GameScene.Render(m_Renderer);

		//------------Start Imgui Pass------------
		ImGuiLayer::StartFrame();
		//m_GameScene.ImGuiRender();
		ImGuiLayer::EndFrame();
		//------------End Imgui Pass-------------

		//------------Core System Update------------
		m_Input.Update();
		m_Window.Update();
		//------------------------------------------
	}
}