#include "ConvexCollider.h"

#include <cmath>
#include <print>
#include <vector>

ConvexCollider::ConvexCollider(
    rp3d::PhysicsCommon* physicsCommon,
    Model& model
)
    : m_PhysicsCommon(physicsCommon),
    m_Model(model)
{
}

void ConvexCollider::Init()
{
    if (Shape != nullptr)
        return;

    if (m_PhysicsCommon == nullptr)
    {
        std::println("ConvexCollider: PhysicsCommon is null");
        return;
    }

    const auto sourceVertices = m_Model.GetVertices();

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
        m_PhysicsCommon->createConvexMesh(vertexArray, messages);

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

    Shape = m_PhysicsCommon->createConvexMeshShape(
        m_ConvexMesh,
        rp3d::Vector3(scale.x, scale.y, scale.z)
    );

    if (Shape == nullptr)
        std::println("ConvexCollider: Shape creation failed");
}

void ConvexCollider::Update()
{
}

void ConvexCollider::Save(nlohmann::json& data)
{
    data["name"] = "Convex Collider";

    data["data"]["model path"] = m_Model.m_Path.c_str();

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