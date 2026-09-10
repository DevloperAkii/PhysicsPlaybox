#include "Application.h"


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
	m_PhysicsThread = std::async(std::launch::async, &Application::PhysicsUpdate, this);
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

		m_GameScene.Update(m_DeltaTime);
		m_GameScene.Render(m_Renderer);

		//------------Start Imgui Pass------------
		ImGuiLayer::StartFrame();
		m_GameScene.ImGuiRender();
		ImGuiLayer::EndFrame();
		//------------End Imgui Pass-------------

		//------------Core System Update------------
		m_Input.Update();
		m_Window.Update();
		//------------------------------------------
	}
	if (m_PhysicsThread.valid())
	{
		m_PhysicsThread.get();
	}
}

void Application::PhysicsUpdate()
{
	// Keep this thread alive as long as the application loop is running
	while (m_Running)
	{
		// Load the atomic value safely so it doesn't change mid-comparison
		float currentAccumulator = m_Accumulator.load();

		if (currentAccumulator >= m_Timestep)
		{
			m_GameScene.PhysicsUpdate(m_Timestep);

			// Atomically subtract the step
			m_Accumulator -= m_Timestep;
		}
		else
		{
			// Crucial: Sleep for 1ms if there is no work to do.
			// Without this, this thread will eat 100% of a CPU core doing empty loops.
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}
}
