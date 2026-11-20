#include "PlayerController.h"
#include "core/Input.h"
#include "PlayerCamera.h"
#include "game/Scene.h"
#include "game/GameObject.h"

#include <print>

PlayerController::PlayerController()
{

}

PlayerController::~PlayerController()
{

}

void PlayerController::Init()
{
	m_Rigidbody = parent->GetComponent<Rigidbody>()->GetRigidbody();
	m_PlayerCamera = parent->GetAttachedScene()->GetGameObjectByName("PlayerCamera");
}

void PlayerController::Update()
{
	if (!m_Rigidbody || !m_PlayerCamera) return;

	m_KeyboardInput = glm::vec2(0.0f);

	if(Input::IsKeyHold(Keycode::KEY_W)) m_KeyboardInput.y = 1.0f;
	if(Input::IsKeyHold(Keycode::KEY_S)) m_KeyboardInput.y = -1.0f;
	if(Input::IsKeyHold(Keycode::KEY_A)) m_KeyboardInput.x = -1.0f;
	if(Input::IsKeyHold(Keycode::KEY_D)) m_KeyboardInput.x = 1.0f;

	if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_SPACE)) m_Rigidbody->applyWorldForceAtCenterOfMass(rp3d::Vector3(0.0f, 500.0f, 0.0f));

	glm::vec3 cameraForward = m_PlayerCamera->transform.GetForwardVector();

	if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_LEFT_SHIFT)) m_Rigidbody->applyWorldForceAtCenterOfMass(
		rp3d::Vector3(cameraForward.x, cameraForward.y, cameraForward.z) * 2000.0f);
}

void PlayerController::PhysicsUpdate()
{
	if (!m_Rigidbody && !m_PlayerCamera) return;

	glm::vec3 cameraRight   = m_PlayerCamera->transform.GetRightVector();
	glm::vec3 cameraForward = m_PlayerCamera->transform.GetForwardVector();

	glm::vec3 playerDirection = cameraForward * m_KeyboardInput.y + cameraRight * m_KeyboardInput.x;
	playerDirection *= 50.0f;

	m_Rigidbody->applyWorldForceAtCenterOfMass(rp3d::Vector3(playerDirection.x, 0.0f, playerDirection.z));
}

void PlayerController::Save(nlohmann::ordered_json& data)
{
	data["type"] = "Player Controller";
}

void PlayerController::Load(nlohmann::ordered_json& data)
{
}
