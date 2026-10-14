#include "PlayerCamera.h"
#include "core/Input.h"
#include "game/Scene.h"

PlayerCamera::PlayerCamera()
{

}

PlayerCamera::~PlayerCamera()
{

}

void PlayerCamera::Init()
{
	m_PlayerTransform = &parent->GetAttachedScene()->GetGameObjectByName("Player")->transform;
}

void PlayerCamera::Update()
{
    // 1. Get raw absolute window mouse coordinates
    float currentMouseX = Input::GetMouseX();
    float currentMouseY = Input::GetMouseY();

    // 2. Initialize tracking on the very first frame to avoid a massive jump snap
    if (m_FirstMouseFrame)
    {
        m_LastMouseX = currentMouseX;
        m_LastMouseY = currentMouseY;
        m_FirstMouseFrame = false;
    }

    // 3. Calculate how much the mouse ACTUALLY moved since the last frame
    float deltaX = currentMouseX - m_LastMouseX;
    float deltaY = currentMouseY - m_LastMouseY;

    // 4. Update tracking positions for the next frame
    m_LastMouseX = currentMouseX;
    m_LastMouseY = currentMouseY;

    // 5. Accumulate the rotation angles using the safe frame-deltas
    m_Yaw   -= deltaX * m_Sensitivity;
    m_Pitch += -deltaY * m_Sensitivity; // Invert Y axis here if needed

    // 6. Clamp the pitch so your camera doesn't flip upside down over your head
    m_Pitch = glm::clamp(m_Pitch, -80.0f, 80.0f);

    // 7. Calculate and assign the orientation quaternion
    glm::quat cameraRotation = glm::quat(glm::vec3(glm::radians(m_Pitch), glm::radians(m_Yaw), 0.0f));
    parent->transform.Rotation = cameraRotation;

    // 8. Calculate position orbiting behind the player target safely
    glm::vec3 offset = cameraRotation * glm::vec3(0.0f, 2.0f, 10.0f);
    parent->transform.Position = m_PlayerTransform->Position + offset;

}


void PlayerCamera::PhysicsUpdate()
{

}


void PlayerCamera::Save(nlohmann::ordered_json& data)
{
    data["type"] = "Player Camera";
}

void PlayerCamera::Load(nlohmann::ordered_json& data)
{

}

glm::mat4 PlayerCamera::GetViewMatrix()
{
    // The View Matrix is simply the inverse of the Camera's World/Model Matrix
    return glm::inverse(parent->transform.GetModelMatrix());
}

