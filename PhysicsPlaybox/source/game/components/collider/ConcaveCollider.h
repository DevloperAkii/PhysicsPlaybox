#pragma once

#include "game/components/Collider.h"
#include "renderer/Model.h"

#include <reactphysics3d/reactphysics3d.h>

class ConcaveCollider : public Collider
{
public:
    ConcaveCollider();
    ~ConcaveCollider() override = default;

    void SetModel(Model* model);

    virtual void Init() override;
    virtual void Update() override;
    virtual void ImGuiRender() override;
    virtual void Save(nlohmann::ordered_json& data) override;
    virtual void Load(nlohmann::ordered_json& data) override;

    virtual void ReCalculateBounds() override;

    inline Model& GetModel() {return *m_Model;}

private:
    Model* m_Model = nullptr;

    rp3d::TriangleMesh* m_TriangleMesh = nullptr;
};