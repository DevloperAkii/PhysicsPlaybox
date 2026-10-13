#pragma once

#include "game/components/Collider.h"
#include "renderer/Model.h"

#include <reactphysics3d/reactphysics3d.h>

class ConcaveCollider : public Collider
{
public:
    ConcaveCollider(
        rp3d::PhysicsCommon* physicsCommon,
        Model& model
    );

    ~ConcaveCollider() override = default;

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

    rp3d::TriangleMesh* m_TriangleMesh = nullptr;
};