#include "ConcaveCollider.h"

#include <cmath>
#include <cstdint>
#include <limits>
#include <print>
#include <vector>

ConcaveCollider::ConcaveCollider(
    rp3d::PhysicsCommon* physicsCommon,
    Model& model
)
    : m_PhysicsCommon(physicsCommon),
    m_Model(model)
{
}

void ConcaveCollider::Init()
{
    if (Shape != nullptr)
        return;

    if (m_PhysicsCommon == nullptr || parent == nullptr)
    {
        std::println("ConcaveCollider: Missing PhysicsCommon or parent");
        return;
    }

    std::vector<glm::vec3> vertices;
    std::vector<int> indices;

    uint64_t vertexOffset = 0;

    for (const auto& mesh : m_Model.Meshes)
    {
        if (mesh.Indices.empty())
            continue;

        if (mesh.Indices.size() % 3 != 0)
        {
            std::println(
                "ConcaveCollider: Mesh index count isn't divisible by 3"
            );
            return;
        }

        if (vertexOffset + mesh.Vertices.size() >
            static_cast<uint64_t>(std::numeric_limits<int>::max()))
        {
            std::println("ConcaveCollider: Too many vertices");
            return;
        }

        for (const auto& vertex : mesh.Vertices)
        {
            const glm::vec3 p = vertex.Position;

            if (!std::isfinite(p.x) ||
                !std::isfinite(p.y) ||
                !std::isfinite(p.z))
            {
                std::println("ConcaveCollider: Invalid vertex");
                return;
            }

            vertices.push_back(p);
        }

        for (uint32_t index : mesh.Indices)
        {
            if (index >= mesh.Vertices.size())
            {
                std::println(
                    "ConcaveCollider: Index {} out of range",
                    index
                );
                return;
            }

            indices.push_back(
                static_cast<int>(vertexOffset + index)
            );
        }

        vertexOffset += mesh.Vertices.size();
    }

    if (vertices.empty() || indices.size() < 3)
    {
        std::println("ConcaveCollider: No valid triangle geometry");
        return;
    }

    std::println(
        "ConcaveCollider: {} vertices, {} triangles",
        vertices.size(),
        indices.size() / 3
    );

    rp3d::TriangleVertexArray vertexArray(
        static_cast<uint32_t>(vertices.size()),
        vertices.data(),
        sizeof(glm::vec3),

        static_cast<uint32_t>(indices.size() / 3),
        indices.data(),
        3 * sizeof(int),

        rp3d::TriangleVertexArray::VertexDataType::VERTEX_FLOAT_TYPE,
        rp3d::TriangleVertexArray::IndexDataType::INDEX_INTEGER_TYPE
    );

    std::vector<rp3d::Message> messages;

    m_TriangleMesh =
        m_PhysicsCommon->createTriangleMesh(vertexArray, messages);

    for (const auto& message : messages)
        std::println("ConcaveCollider: {}", message.text);

    if (m_TriangleMesh == nullptr)
    {
        std::println("ConcaveCollider: Triangle mesh creation failed");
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
        std::println("ConcaveCollider: Invalid scale");
        return;
    }

    Shape = m_PhysicsCommon->createConcaveMeshShape(
        m_TriangleMesh,
        rp3d::Vector3(scale.x, scale.y, scale.z)
    );

    if (Shape == nullptr)
        std::println("ConcaveCollider: Shape creation failed");
}

void ConcaveCollider::Update()
{
}

void ConcaveCollider::Save(nlohmann::json& data)
{
    data["name"] = "Concave Collider";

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

void ConcaveCollider::ReCalculateBounds()
{
    auto* shape = dynamic_cast<rp3d::ConcaveMeshShape*>(Shape);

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