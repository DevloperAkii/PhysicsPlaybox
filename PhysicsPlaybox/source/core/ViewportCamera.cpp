#include "ViewportCamera.h"

#include <glm/gtc/matrix_transform.hpp>
#include "Input.h"
#include "Input.h"

ViewportCamera::ViewportCamera(Framebuffer& framebuffer) : m_Framebuffer(framebuffer)
{
    m_LastX = m_Framebuffer.GetFramebufferSize().x / 2.0f;
    m_LastY = m_Framebuffer.GetFramebufferSize().y / 2.0f;
    UpdateCameraVector();
}

ViewportCamera::~ViewportCamera()
{

}

glm::mat4& ViewportCamera::GetViewMatrix()
{
    m_ViewMatrix = glm::lookAt(m_Position, m_Position + m_Front, m_Up);
    return m_ViewMatrix;
}

glm::mat4& ViewportCamera::GetProjectionMatrix()
{
    m_ProjectionMatrix = glm::perspective(glm::radians(m_FieldOfView),
        (float)m_Framebuffer.GetFramebufferSize().x / (float)m_Framebuffer.GetFramebufferSize().y, m_NearPlane, m_FarPlane);
    return m_ProjectionMatrix;
}

void ViewportCamera::Update(float deltaTime)
{
    ProcessKeyboard(deltaTime);
    ProcessMouseMovement();
    UpdateCameraVector();
    m_Rotation = glm::quat_cast(m_ViewMatrix);
}

void ViewportCamera::SetPosition(glm::vec3 newPosition)
{
	m_Position = newPosition;
	UpdateCameraVector();
}

void ViewportCamera::SetForward(glm::vec3 newForward)
{
    m_Front = newForward;
    UpdateCameraVector();
}

glm::vec4 ViewportCamera::GetBackgroundColor()
{
    return m_ClearColor;
}

Framebuffer& ViewportCamera::GetFramebuffer()
{
    return m_Framebuffer;
}

void ViewportCamera::SetBackgroundColor(glm::vec4 newColor)
{
    m_ClearColor = newColor;
}

bool ViewportCamera::IsMoving()
{
    return m_Moving;
}

glm::vec3& ViewportCamera::GetPosition()
{
    return m_Position;
}

glm::quat& ViewportCamera::GetRotation()
{
    return m_Rotation;
}

glm::vec3& ViewportCamera::GetForward()
{
    return m_Front;
}

void ViewportCamera::UpdateCameraVector()
{
    // calculate the new Front vector
    glm::vec3 front;
    front.x = cos(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
    front.y = sin(glm::radians(m_Pitch));
    front.z = sin(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
    m_Front = glm::normalize(front);
    // also re-calculate the Right and Up vector
    m_Right = glm::normalize(glm::cross(m_Front, m_WorldUp));  // normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
    m_Up = glm::normalize(glm::cross(m_Right, m_Front));
}

void ViewportCamera::ProcessKeyboard(float deltaTime)
{
    if (Input::IsMouseButtonHold(MouseButton::Right))
    {
        Input::CaptureCursor(true);

        float velocity = m_MovementSpeed * deltaTime;
        if (Input::IsKeyHold(Keycode::KEY_W))
        {
            m_Position += m_Front * velocity;
        }
        if (Input::IsKeyHold(Keycode::KEY_S))
        {
            m_Position -= m_Front * velocity;
        }
        if (Input::IsKeyHold(Keycode::KEY_A))
        {
            m_Position -= m_Right * velocity;
        }
        if (Input::IsKeyHold(Keycode::KEY_D))
        {
            m_Position += m_Right * velocity;
        }
        if (Input::IsKeyHold(Keycode::KEY_E))
        {
            m_Position += m_Up * velocity;
        }
        if (Input::IsKeyHold(Keycode::KEY_Q))
        {
            m_Position -= m_Up * velocity;
        }

        m_Moving = true;
    }
    else
    {
        Input::CaptureCursor(false);
        m_Moving = false;
    }
}
void ViewportCamera::ProcessMouseMovement()
{
    float xpos = Input::GetMouseX();
    float ypos = Input::GetMouseY();

    if (m_FirstMouse)
    {
        m_LastX = xpos;
        m_LastY = ypos;
        m_FirstMouse = false;
    }

    float xoffset = xpos - m_LastX;
    float yoffset = m_LastY - ypos; // reversed since y-coordinates go from bottom to top

    m_LastX = xpos;
    m_LastY = ypos;

    xoffset *= m_MouseSensitivity;
    yoffset *= m_MouseSensitivity;

    if (Input::IsMouseButtonHold(MouseButton::Right))
    {
        m_Yaw += xoffset;
        m_Pitch += yoffset;

        if (m_Pitch > 89.0f)
            m_Pitch = 89.0f;
        if (m_Pitch < -89.0f)
            m_Pitch = -89.0f;

        double scrollOffsetY = Input::GetMouseScrollY();
        bool scrolling = (scrollOffsetY > 0.0 || scrollOffsetY < 0.0);

        if (scrolling)
        {
            m_MovementSpeed += (float)scrollOffsetY;
            m_MovementSpeed = glm::clamp(m_MovementSpeed, 1.0f, 100.0f);
        }
    }
}