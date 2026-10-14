#pragma once
#include <reactphysics3d/reactphysics3d.h>

#include "game/components/Collider.h"

class SphereCollider : public Collider
{
public:
	SphereCollider();
	~SphereCollider();

	virtual void Init() override;
	virtual void Update() override;
	virtual void ImGuiRender() override;
	virtual void Save(nlohmann::ordered_json& data) override;
	virtual void Load(nlohmann::ordered_json& data) override;
	virtual void ReCalculateBounds() override;
};