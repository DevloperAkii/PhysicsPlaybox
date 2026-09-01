#include "Input.h"
#include "Input.h"
#include <GLFW/glfw3.h>
#include <cstring>

Input::Input()
{
    std::memset(m_CurrentStates, 0, sizeof(m_CurrentStates));
    std::memset(m_PreviousStates, 0, sizeof(m_PreviousStates));
    std::memset(m_CurrentMouseButtons, 0, sizeof(m_CurrentMouseButtons));
    std::memset(m_PreviousMouseButtons, 0, sizeof(m_PreviousMouseButtons));
}

Input::~Input()
{

}

// --- PUBLIC BUTTON QUERIES ---

bool Input::IsMouseButtonPressedCurrentFrame(MouseButton button) {
    int b = (int)button;
    return m_CurrentMouseButtons[b] && !m_PreviousMouseButtons[b];
}

bool Input::IsMouseButtonHold(MouseButton button) {
    return m_CurrentMouseButtons[(int)button];
}

bool Input::IsMouseButtonReleasedCurrentFrame(MouseButton button) {
    int b = (int)button;
    return !m_CurrentMouseButtons[b] && m_PreviousMouseButtons[b];
}

bool Input::IsKeyPressedCurrentFrame(Keycode key)
{
    int k = (int)key;
    return m_CurrentStates[k] && !m_PreviousStates[k];
}

bool Input::IsKeyHold(Keycode key)
{
    return m_CurrentStates[(int)key];
}

bool Input::IsKeyReleasedCurrentFrame(Keycode key)
{
    int k = (int)key;
    return !m_CurrentStates[k] && m_PreviousStates[k];
}

void Input::CaptureCursor(bool value)
{
    // This Temp
    glfwSetInputMode(glfwGetCurrentContext(), GLFW_CURSOR, value ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    //
}

void Input::KeyboardInputCallback(int key, int scancode, int action, int mods)
{
    if (key < 0 || key >= 350) return;

    if (action == GLFW_PRESS)
    {
        m_CurrentStates[key] = true;
    }
    else if (action == GLFW_RELEASE)
    {
        m_CurrentStates[key] = false;
    }
}


void Input::MouseButtonCallback(int button, int action, int mods) {
    if (button < 0 || button >= 8) return;

    if (action == GLFW_PRESS)        m_CurrentMouseButtons[button] = true;
    else if (action == GLFW_RELEASE) m_CurrentMouseButtons[button] = false;
}

void Input::MousePositionCallback(double xpos, double ypos) {
    m_CurrentMouseX = xpos;
    m_CurrentMouseY = ypos;

    // Handles initial application window entrance gracefully
    m_PreviousMouseX = xpos;
    m_PreviousMouseY = ypos;
}

void Input::MouseScrollCallback(double xoffset, double yoffset) {
    m_ScrollX = xoffset;
    m_ScrollY = yoffset; // This handles vertical mouse wheel rotation
}

void Input::Update()
{
    // 1. Snapshot keyboard timeline
    std::memcpy(m_PreviousStates, m_CurrentStates, sizeof(m_CurrentStates));

    // 2. Snapshot mouse button timeline using fast memory block duplication
    std::memcpy(m_PreviousMouseButtons, m_CurrentMouseButtons, sizeof(m_CurrentMouseButtons));

    // 3. Compute structural directional vector motion (Delta)
    m_MouseDeltaX = m_CurrentMouseX - m_PreviousMouseX;
    m_MouseDeltaY = m_CurrentMouseY - m_PreviousMouseY; // Invert here if you want up to be positive

    // Save position references for the next frame boundary check
    m_PreviousMouseX = m_CurrentMouseX;
    m_PreviousMouseY = m_CurrentMouseY;

    // 4. Reset scroll offsets (since scroll wheels do not generate a "release" event)
    m_ScrollX = 0.0;
    m_ScrollY = 0.0;
}