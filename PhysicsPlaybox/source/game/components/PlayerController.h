#pragma once
#include "game/Component.h"
#include "game/components/Rigidbody.h"

#include <glm/glm.hpp>

#include <memory>
#include <vector>
#include <string>

class GameObject;

class PlayerController : public Component
{
public:
	PlayerController();
	~PlayerController();

	virtual void Init() override;
	virtual void Update() override;
	virtual void PhysicsUpdate() override;

	virtual void Save(nlohmann::ordered_json& data) override;
	virtual void Load(nlohmann::ordered_json& data) override;
private:
	rp3d::RigidBody* m_Rigidbody = nullptr;
	glm::vec2 m_KeyboardInput = glm::vec3(0.0f);
	std::shared_ptr<GameObject> m_PlayerCamera;
};