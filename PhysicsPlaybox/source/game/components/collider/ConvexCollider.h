#pragma once

#include "game/components/Collider.h"
#include "renderer/Model.h"

#include <reactphysics3d/reactphysics3d.h>

class ConvexCollider : public Collider
{
public:
    ConvexCollider(
        rp3d::PhysicsCommon* physicsCommon,
        Model& model
    );

    ~ConvexCollider() override = default;

    void Init() override;
    void Update() override;
    void Save(nlohmann::json& data) override;
    void ReCalculateBounds() override;
    Model& GetModel() {
        return m_Model;
    }
private:
    rp3d::PhysicsCommon* m_PhysicsCommon = nullptr;
    Model& m_Model;

    rp3d::ConvexMesh* m_ConvexMesh = nullptr;
};