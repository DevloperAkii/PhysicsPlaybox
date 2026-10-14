#include "ConvexCollider.h"
#include "core/ResourceManager.h"
#include "game/Scene.h"

#include <cmath>
#include <print>
#include <vector>

ConvexCollider::ConvexCollider()
{
}

void ConvexCollider::SetModel(Model* model)
{
    m_Model = model;
}

void ConvexCollider::Init()
{
    if (Shape != nullptr)
        return;

    auto scene = parent->GetAttachedScene();

    const auto sourceVertices = m_Model->GetVertices();

    std::vector<glm::vec3> positions;
    positions.reserve(sourceVertices.size());

    // Remove invalid and nearly duplicate positions.
    constexpr float epsilon = 0.00001f;
    constexpr float epsilonSquared = epsilon * epsilon;

    for (const auto& vertex : sourceVertices)
    {
        const glm::vec3 p = vertex.Position;

        if (!std::isfinite(p.x) ||
            !std::isfinite(p.y) ||
            !std::isfinite(p.z))
        {
            continue;
        }

        bool duplicate = false;

        for (const glm::vec3& existing : positions)
        {
            if (glm::dot(p - existing, p - existing)
                < epsilonSquared)
            {
                duplicate = true;
                break;
            }
        }

        if (!duplicate)
            positions.push_back(p);
    }

    if (positions.size() < 4)
    {
        std::println(
            "ConvexCollider: Need at least 4 unique valid vertices"
        );
        return;
    }

    // QuickHull computes a convex hull from these positions.
    rp3d::VertexArray vertexArray(
        positions.data(),
        sizeof(glm::vec3),
        static_cast<int>(positions.size()),
        rp3d::VertexArray::DataType::VERTEX_FLOAT_TYPE
    );

    std::vector<rp3d::Message> messages;

    m_ConvexMesh =
        scene->physicsCommon.createConvexMesh(vertexArray, messages);

    for (const auto& message : messages)
        std::println("ConvexCollider: {}", message.text);

    if (m_ConvexMesh == nullptr)
    {
        std::println("ConvexCollider: Convex mesh creation failed");
        return;
    }

    const glm::vec3 scale =
        Bound.Scale * parent->transform.Scale;

    if (!std::isfinite(scale.x) ||
        !std::isfinite(scale.y) ||
        !std::isfinite(scale.z) ||
        scale.x <= 0.0f ||
        scale.y <= 0.0f ||
        scale.z <= 0.0f)
    {
        std::println("ConvexCollider: Invalid scale");
        return;
    }

    Shape = scene->physicsCommon.createConvexMeshShape(
        m_ConvexMesh,
        rp3d::Vector3(scale.x, scale.y, scale.z)
    );

    if (Shape == nullptr)
        std::println("ConvexCollider: Shape creation failed");
}

void ConvexCollider::Update()
{
}

void ConvexCollider::ImGuiRender()
{
    if (ImGui::CollapsingHeader("Convex Collider", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Indent(); // Indent contents slightly for a clean hierarchy
        ImGui::Unindent();
        ImGui::Spacing();
    }
}

void ConvexCollider::Save(nlohmann::ordered_json& data)
{
    data["name"] = "Convex Collider";

    data["data"]["model path"] = m_Model->m_Path.c_str();

    data["data"]["bounds"]["position"] = {
        Bound.Position.x,
        Bound.Position.y,
        Bound.Position.z
    };

    data["data"]["bounds"]["rotation"] = {
        Bound.Rotation.x,
        Bound.Rotation.y,
        Bound.Rotation.z,
        Bound.Rotation.w
    };

    data["data"]["bounds"]["scale"] = {
        Bound.Scale.x,
        Bound.Scale.y,
        Bound.Scale.z
    };
}

void ConvexCollider::Load(nlohmann::ordered_json& data)
{
    std::string modelPath =
        data["data"].value("model path", "");

    if (modelPath.empty())
    {
        std::println(
            "Warning: Convex Collider model path missing for object: {}",
            parent->name
        );
    }

    m_Model = ResourceManager::LoadModel(modelPath).get();

    if (!m_Model)
    {
        std::println(
            "Warning: Failed to load Convex Collider model: {}",
            modelPath
        );
    }

    auto boundsPos = data["data"]["bounds"]["position"];
    Bound.Position = {
        boundsPos[0], boundsPos[1], boundsPos[2]
    };

    auto boundsRot = data["data"]["bounds"]["rotation"];
    Bound.Rotation = {
        boundsRot[3], boundsRot[0],
        boundsRot[1], boundsRot[2]
    };

    auto boundsScale = data["data"]["bounds"]["scale"];
    Bound.Scale = {
        boundsScale[0], boundsScale[1], boundsScale[2]
    };
}

void ConvexCollider::ReCalculateBounds()
{
    auto* shape = dynamic_cast<rp3d::ConvexMeshShape*>(Shape);

    if (shape == nullptr || parent == nullptr)
        return;

    const glm::vec3 scale =
        Bound.Scale * parent->transform.Scale;

    if (scale.x <= 0.0f ||
        scale.y <= 0.0f ||
        scale.z <= 0.0f)
        return;

    shape->setScale(
        rp3d::Vector3(scale.x, scale.y, scale.z)
    );
}