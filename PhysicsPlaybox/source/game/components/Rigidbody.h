#pragma once
#include <memory>


#include <reactphysics3d/reactphysics3d.h>
#include <glm/gtc/quaternion.hpp>

#include "game/Component.h"
#include "Collider.h"

class Rigidbody : public Component 
{
public:
	Rigidbody(reactphysics3d::PhysicsWorld* physicsWorld, reactphysics3d::BodyType bodyType);
	~Rigidbody();

	virtual void Init() override;
	virtual void Update() override;
	virtual void PhysicsUpdate() override;
	virtual void Save(nlohmann::json& data) override;

	void SetPosition(glm::vec3 newPosition);
	void SetRotation(glm::quat newRotation);
	void SetGravity(bool gravity);

	inline rp3d::BodyType GetBodyType() {return m_BodyType;}

	rp3d::RigidBody* GetRigidbody() {return m_Rigidbody;}
private:
	reactphysics3d::RigidBody* m_Rigidbody = nullptr;
	reactphysics3d::PhysicsWorld* m_PhysicsWorld = nullptr;
	reactphysics3d::BodyType m_BodyType;
	Collider* m_Collider = nullptr;

	glm::vec3 m_RigidbodyLocalPosition = glm::vec3(0.0f);
	glm::quat m_RigidbodyLocalRotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
};