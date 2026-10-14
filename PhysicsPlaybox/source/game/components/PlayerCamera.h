#pragma once
#include "game/Component.h"
#include "game/components/PlayerController.h"

#include <glm/glm.hpp>

class PlayerCamera : public Component
{
public:
	PlayerCamera();
	~PlayerCamera();

	virtual void Init() override;
	virtual void Update() override;
	virtual void PhysicsUpdate() override;
	virtual void Save(nlohmann::ordered_json& data) override;
	virtual void Load(nlohmann::ordered_json& data) override;

	glm::mat4 GetViewMatrix();
private:
    Transform* m_PlayerTransform;

    // Core structural fixes
    float m_Yaw = 0.0f;          // Stores accumulated horizontal rotation
    float m_Pitch = 0.0f;        // Stores accumulated vertical rotation
    float m_Sensitivity = 0.1f;   // Lower this if rotation is too fast

    // Mouse Delta Tracking
    float m_LastMouseX = 0.0f;
    float m_LastMouseY = 0.0f;
    bool m_FirstMouseFrame = true;
};