#pragma once

#include "game/components/Collider.h"
#include "renderer/Model.h"

#include <reactphysics3d/reactphysics3d.h>

class ConvexCollider : public Collider
{
public:
    ConvexCollider();
    ~ConvexCollider() override = default;

    void SetModel(Model* model);

    void Init() override;
    void Update() override;
    void ImGuiRender() override;
    void Save(nlohmann::ordered_json& data) override;
    void Load(nlohmann::ordered_json& data) override;
    void ReCalculateBounds() override;
    Model& GetModel() {return *m_Model;}
private:
    Model* m_Model;

    rp3d::ConvexMesh* m_ConvexMesh = nullptr;
};