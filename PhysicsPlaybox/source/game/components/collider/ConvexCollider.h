#pragma once
#include "game/components/Collider.h"

#include "renderer/Model.h"
#include <reactphysics3d/reactphysics3d.h>

class ConvexCollider : public Collider
{
public:
	ConvexCollider(reactphysics3d::PhysicsCommon* physicsCommon, Model& model);
	~ConvexCollider();

	virtual void Init() override;
	virtual void Update() override;
	virtual void Save(nlohmann::json& data) override;
	virtual void ReCalculateBounds() override;
private:
	reactphysics3d::PhysicsCommon* m_PhysicsCommon;
	Model& m_Model;

	reactphysics3d::ConvexMesh* m_ConvexMesh = nullptr;
};