#pragma once
#include <reactphysics3d/reactphysics3d.h>

#include "game/components/Collider.h"

class SphereCollider : public Collider
{
public:
	SphereCollider(reactphysics3d::PhysicsCommon* physicsCommon);
	~SphereCollider();

	virtual void Init() override;
	virtual void Update() override;
	virtual void Save(nlohmann::json& data) override;
	virtual void ReCalculateBounds() override;
private:
	reactphysics3d::PhysicsCommon* m_PhysicsCommon;
};