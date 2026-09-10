#pragma once

#include "game/components/Collider.h"
#include "renderer/Model.h"

#include <reactphysics3d/reactphysics3d.h>

class ConcaveCollider : public Collider
{
public:
    ConcaveCollider(
        reactphysics3d::PhysicsCommon* physicsCommon,
        Model& model
    );

    ~ConcaveCollider();

    void Init() override;
    void Update() override;

private:
    reactphysics3d::PhysicsCommon* m_PhysicsCommon;
    Model& m_Model;

    reactphysics3d::TriangleMesh* m_TriangleMesh = nullptr;
};