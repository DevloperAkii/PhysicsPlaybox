#include "Window.h"

#include <glad/glad.h>
#include <glfw/glfw3.h>

#include <print>

Window::Window(WindowProperties properties) : m_WindowProperties(properties)
{
	if (!s_InitGlfw) 
	{
		if (!glfwInit()) std::println("Failed To Initialize Glfw");
		s_InitGlfw = true;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	m_Handle = glfwCreateWindow(properties.Width, properties.Height, properties.WindowName.c_str(), nullptr, nullptr);

	glfwMakeContextCurrent(m_Handle);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) std::println("failed to load open gl");

	glfwSetWindowUserPointer(m_Handle, &m_WindowData);

	glfwSetKeyCallback(m_Handle, [](GLFWwindow* window, int keycode, int scancode, int action, int mods)
		{
			WindowData* data = (WindowData*)glfwGetWindowUserPointer(window);
			if(data->WindowKeyEvent) data->WindowKeyEvent(keycode, scancode, action, mods);
		});
	glfwSetMouseButtonCallback(m_Handle, [](GLFWwindow* window, int button, int action, int mods)
		{
			WindowData* data = (WindowData*)glfwGetWindowUserPointer(window);
			if(data->WindowMouseButtonEvent) data->WindowMouseButtonEvent(button, action, mods);
		});
	glfwSetCursorPosCallback(m_Handle, [](GLFWwindow* window, double xpos, double ypos)
		{
			WindowData* data = (WindowData*)glfwGetWindowUserPointer(window);
			if(data->WindowMousePositionEvent) data->WindowMousePositionEvent(xpos, ypos);
		});
	glfwSetScrollCallback(m_Handle, [](GLFWwindow* window, double xoffset, double yoffset)
		{
			WindowData* data = (WindowData*)glfwGetWindowUserPointer(window);
			if(data->WindowScrollEvent) data->WindowScrollEvent(xoffset, yoffset);
		});
	glfwSetWindowSizeCallback(m_Handle, [](GLFWwindow* window, int w, int h)
		{
			WindowData* data = (WindowData*)glfwGetWindowUserPointer(window);
			if(data->WindowResizeEvent) data->WindowResizeEvent(w, h);
		});
	glfwSetWindowCloseCallback(m_Handle, [](GLFWwindow* window)
		{
			WindowData* data = (WindowData*)glfwGetWindowUserPointer(window);
			if(data->WindowCloseEvent) data->WindowCloseEvent();
		});
}
Window::~Window() 
{

}

uint32_t& Window::GetWidth()
{
	return m_WindowProperties.Width;
}

uint32_t& Window::GetHeight()
{
	return m_WindowProperties.Height;
}

void Window::Update() 
{
	glfwPollEvents();
	glfwSwapBuffers(m_Handle);
}

void Window::SetVSync(bool sync)
{
	glfwSwapInterval(sync);
}

float Window::GetCurrentTime()
{
	return (float)glfwGetTime();
}

void Window::SetWindowKeyEvent(std::function<void(int keycode, int scancode, int action, int mods)> windowKeyEvent)
{
	m_WindowData.WindowKeyEvent = windowKeyEvent;
}

void Window::SetWindowMouseButtonEvent(std::function<void(int button, int action, int mods)> windowMouseButtonEvent)
{
	m_WindowData.WindowMouseButtonEvent = windowMouseButtonEvent;
}

void Window::SetWindowMousePositionEvent(std::function<void(double xpos, double ypos)> windowMousePositionEvent)
{
	m_WindowData.WindowMousePositionEvent = windowMousePositionEvent;
}

void Window::SetWindowScrollEvent(std::function<void(double xoffset, double yoffset)> windowScrollEvent)
{
	m_WindowData.WindowScrollEvent = windowScrollEvent;
}

void Window::SetWindowResizeEvent(std::function<void(int w, int h)> windowResizeEvent)
{
	m_WindowData.WindowResizeEvent = windowResizeEvent;
}

void Window::SetWindowCloseEvent(std::function<void()> windowCloseEvent)
{
	m_WindowData.WindowCloseEvent = windowCloseEvent;
}
