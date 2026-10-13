#include "ConcaveCollider.h"
#include <print>

ConcaveCollider::ConcaveCollider(
    reactphysics3d::PhysicsCommon* physicsCommon,
    Model& model
)
    : m_PhysicsCommon(physicsCommon),
    m_Model(model)
{
}

ConcaveCollider::~ConcaveCollider()
{
}

void ConcaveCollider::Init()
{
    std::vector<glm::vec3> vertices;
    std::vector<uint32_t> indices;

    uint32_t vertexOffset = 0;

    for (const auto& mesh : m_Model.Meshes)
    {
        // Copy positions
        for (const auto& vertex : mesh.Vertices)
        {
            vertices.push_back(vertex.Position);
        }

        // Copy indices, adjusted for this mesh's vertex offset
        for (uint32_t index : mesh.Indices)
        {
            indices.push_back(index + vertexOffset);
        }

        vertexOffset += static_cast<uint32_t>(mesh.Vertices.size());
    }

    if (vertices.empty() || indices.empty())
    {
        std::println("ERROR: ConcaveCollider has no geometry");
        return;
    }

    std::println(
        "ConcaveCollider: {} vertices, {} indices, {} triangles",
        vertices.size(),
        indices.size(),
        indices.size() / 3
    );

    // RP3D vertex array
    reactphysics3d::TriangleVertexArray vertexArray(
        static_cast<uint32_t>(vertices.size()),
        vertices.data(),
        sizeof(glm::vec3),

        static_cast<uint32_t>(indices.size() / 3),
        indices.data(),
        3 * sizeof(uint32_t),

        reactphysics3d::TriangleVertexArray::VertexDataType::VERTEX_FLOAT_TYPE,
        reactphysics3d::TriangleVertexArray::IndexDataType::INDEX_INTEGER_TYPE
    );

    std::vector<rp3d::Message> messages;
    m_TriangleMesh =
        m_PhysicsCommon->createTriangleMesh(vertexArray, messages);

    for (auto& msg : messages) std::println("{}", msg.text);

    if (m_TriangleMesh == nullptr)
    {
        std::println("ERROR: Failed to create TriangleMesh");
        return;
    }

    Shape = m_PhysicsCommon->createConcaveMeshShape(
        m_TriangleMesh
    );
}

void ConcaveCollider::Update()
{
}

void ConcaveCollider::Save(nlohmann::json& data)
{
    data["name"] = "Concave Collider";
}

void ConcaveCollider::ReCalculateBounds()
{
    //TODO
}
