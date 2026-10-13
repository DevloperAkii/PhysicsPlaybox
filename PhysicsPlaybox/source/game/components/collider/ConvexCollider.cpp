#include "ConvexCollider.h"

#include <print>

ConvexCollider::ConvexCollider(reactphysics3d::PhysicsCommon* physicsCommon, Model& model)
	:m_PhysicsCommon(physicsCommon), m_Model(model)
{

}

ConvexCollider::~ConvexCollider()
{

}

void ConvexCollider::Init()
{
	std::vector<Vertex> vertices = m_Model.GetVertices();

    if (vertices.empty())
    {
        std::println("ERROR: ConvexCollider has no vertices");
        return;
    }

    std::vector<glm::vec3> vertexPositions;

    for (const auto& vertex : vertices) vertexPositions.push_back(vertex.Position);

    reactphysics3d::VertexArray vertexArray(
        vertexPositions.data(),
        sizeof(glm::vec3),
        static_cast<int>(vertexPositions.size()),
        reactphysics3d::VertexArray::DataType::VERTEX_FLOAT_TYPE
    );

    std::vector<reactphysics3d::Message> messages;

    m_ConvexMesh =
        m_PhysicsCommon->createConvexMesh(vertexArray, messages);

    for (const auto& message : messages)
    {
        std::println("ConvexMesh: {}", message.text);
    }

    if (m_ConvexMesh == nullptr)
    {
        std::println("ERROR: Failed to create ConvexMesh");
        return;
    }

    rp3d::Vector3 scale = reactphysics3d::Vector3(Bound.Scale.x * parent->transform.Scale.x,
        Bound.Scale.y * parent->transform.Scale.y,Bound.Scale.z * parent->transform.Scale.z);

    Shape = m_PhysicsCommon->createConvexMeshShape(
        m_ConvexMesh,
        scale
    );
}

void ConvexCollider::Update()
{

}

void ConvexCollider::Save(nlohmann::json& data)
{
    data["name"] = "Convex Collider";
}

void ConvexCollider::ReCalculateBounds()
{
    //TODO
}
