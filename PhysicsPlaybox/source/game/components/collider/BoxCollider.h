#pragma once
#include <reactphysics3d/reactphysics3d.h>

#include "game/components/Collider.h"

class BoxCollider : public Collider
{
public:
	BoxCollider(reactphysics3d::PhysicsCommon* physicsCommon);
	~BoxCollider();

	virtual void Init() override;
	virtual void Update() override; 
private:
	reactphysics3d::PhysicsCommon* m_PhysicsCommon;
};