#pragma once
#include <string>
#include <functional>

struct GLFWwindow;

struct WindowProperties 
{
	uint32_t Width  = 0;
	uint32_t Height = 0;
	std::string WindowName = "Untitled";
};

class WindowData 
{
public:
	std::function<void(int keycode, int scancode, int action, int mods)> WindowKeyEvent;
	std::function<void(int button, int action, int mods)> WindowMouseButtonEvent;
	std::function<void(double xpos, double ypos)> WindowMousePositionEvent;
	std::function<void(double xoffset, double yoffset)> WindowScrollEvent;
	std::function<void(int w, int h)> WindowResizeEvent;
	std::function<void()> WindowCloseEvent;
};

class Window
{
public:
	Window(WindowProperties properties);
	~Window();

	uint32_t& GetWidth();
	uint32_t& GetHeight();

	void Update();
	void SetVSync(bool sync);
	float GetCurrentTime();

	void SetWindowKeyEvent(std::function<void(int keycode, int scancode, int action, int mods)> windowKeyEvent);
	void SetWindowMouseButtonEvent(std::function<void(int button, int action, int mods)> windowMouseButtonEvent);
	void SetWindowMousePositionEvent(std::function<void(double xpos, double ypos)> windowMousePositionEvent);
	void SetWindowScrollEvent(std::function<void(double xoffset, double yoffset)> windowScrollEvent);
	void SetWindowResizeEvent(std::function<void(int w, int h)> windowResizeEvent);
	void SetWindowCloseEvent(std::function<void()> windowCloseEvent);
private:
	inline static bool s_InitGlfw = false;

	WindowProperties m_WindowProperties;
	WindowData m_WindowData;
	GLFWwindow* m_Handle = nullptr;
};