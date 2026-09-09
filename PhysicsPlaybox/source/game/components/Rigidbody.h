#pragma once
#include <memory>

#include <reactphysics3d/reactphysics3d.h>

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
private:
	reactphysics3d::RigidBody* m_Rigidbody;
	reactphysics3d::PhysicsWorld* m_PhysicsWorld;
	reactphysics3d::BodyType m_BodyType;
	Collider* m_Collider = nullptr;
};