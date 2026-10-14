#pragma once
#include <memory>


#include <reactphysics3d/reactphysics3d.h>
#include <glm/gtc/quaternion.hpp>

#include "game/Component.h"
#include "Collider.h"

class Rigidbody : public Component 
{
public:
	Rigidbody();
	~Rigidbody();

	virtual void Init() override;
	virtual void Update() override;
	virtual void ImGuiRender() override;
	virtual void PhysicsUpdate() override;

	virtual void Save(nlohmann::ordered_json& data) override;
	virtual void Load(nlohmann::ordered_json& data) override;

	void SetPosition(glm::vec3 newPosition);
	void SetRotation(glm::quat newRotation);
	void SetGravity(bool gravity);

	inline rp3d::BodyType GetBodyType() {return m_BodyType;}
	inline void SetBodyType(rp3d::BodyType type) { m_BodyType = type;}

	rp3d::RigidBody* GetRigidbody() {return m_Rigidbody;}
private:
	reactphysics3d::RigidBody* m_Rigidbody = nullptr;
	reactphysics3d::BodyType m_BodyType = rp3d::BodyType::STATIC;
	Collider* m_Collider = nullptr;

	glm::vec3 m_RigidbodyLocalPosition = glm::vec3(0.0f);
	glm::quat m_RigidbodyLocalRotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);

	int m_CurrentBodyTypeIndex = 0;
};