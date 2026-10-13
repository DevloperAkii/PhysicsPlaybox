#pragma once

#include <vector>
#include <cmath>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include <reactphysics3d/reactphysics3d.h>

#include "game/GameObject.h"
#include "game/components/Collider.h"
#include "game/components/collider/ConvexCollider.h"
#include "game/components/collider/ConcaveCollider.h"

inline void AddDebugLine(
    std::vector<glm::vec3>& vertices,
    const glm::mat4& transform,
    const glm::vec3& a,
    const glm::vec3& b)
{
    vertices.push_back(glm::vec3(transform * glm::vec4(a, 1.0f)));
    vertices.push_back(glm::vec3(transform * glm::vec4(b, 1.0f)));
}

inline void AddBoxWireframe(
    std::vector<glm::vec3>& vertices,
    const glm::mat4& transform,
    const glm::vec3& h)
{
    glm::vec3 p[8] = {
        {-h.x, -h.y, -h.z},
        { h.x, -h.y, -h.z},
        { h.x,  h.y, -h.z},
        {-h.x,  h.y, -h.z},
        {-h.x, -h.y,  h.z},
        { h.x, -h.y,  h.z},
        { h.x,  h.y,  h.z},
        {-h.x,  h.y,  h.z}
    };

    const int edges[12][2] = {
        {0,1}, {1,2}, {2,3}, {3,0},
        {4,5}, {5,6}, {6,7}, {7,4},
        {0,4}, {1,5}, {2,6}, {3,7}
    };

    for (const auto& edge : edges)
        AddDebugLine(vertices, transform,
            p[edge[0]], p[edge[1]]);
}

inline void AddSphereWireframe(
    std::vector<glm::vec3>& vertices,
    const glm::mat4& transform,
    float radius)
{
    constexpr int segments = 24;
    constexpr int rings = 12;
    constexpr float PI = 3.14159265359f;

    // Latitude rings.
    for (int ring = 1; ring < rings; ++ring)
    {
        float latitude =
            -PI / 2.0f + PI * ring / rings;

        float y = radius * std::sin(latitude);
        float ringRadius = radius * std::cos(latitude);

        for (int i = 0; i < segments; ++i)
        {
            float a = 2.0f * PI * i / segments;
            float b = 2.0f * PI * (i + 1) / segments;

            AddDebugLine(vertices, transform,
                { ringRadius * std::cos(a), y,
                 ringRadius * std::sin(a) },
                { ringRadius * std::cos(b), y,
                 ringRadius * std::sin(b) });
        }
    }

    // Longitude arcs.
    for (int i = 0; i < segments; i += 2)
    {
        float longitude = 2.0f * PI * i / segments;

        for (int j = 0; j < rings; ++j)
        {
            float a = -PI / 2.0f + PI * j / rings;
            float b = -PI / 2.0f + PI * (j + 1) / rings;

            AddDebugLine(vertices, transform,
                { radius * std::cos(a) * std::cos(longitude),
                 radius * std::sin(a),
                 radius * std::cos(a) * std::sin(longitude) },
                { radius * std::cos(b) * std::cos(longitude),
                 radius * std::sin(b),
                 radius * std::cos(b) * std::sin(longitude) });
        }
    }
}
inline void AddMeshWireframe(
    std::vector<glm::vec3>& out,
    const glm::mat4& transform,
    const std::vector<Vertex>& vertices,
    const std::vector<uint32_t>& indices)
{
    auto addTriangleEdge = [&](uint32_t a, uint32_t b)
        {
            if (a >= vertices.size() || b >= vertices.size())
                return;

            glm::vec4 p1 = transform *
                glm::vec4(vertices[a].Position, 1.0f);

            glm::vec4 p2 = transform *
                glm::vec4(vertices[b].Position, 1.0f);

            out.emplace_back(p1);
            out.emplace_back(p2);
        };

    for (size_t i = 0; i + 2 < indices.size(); i += 3)
    {
        const uint32_t a = indices[i];
        const uint32_t b = indices[i + 1];
        const uint32_t c = indices[i + 2];

        if (a >= vertices.size() ||
            b >= vertices.size() ||
            c >= vertices.size())
            continue;

        addTriangleEdge(a, b);
        addTriangleEdge(b, c);
        addTriangleEdge(c, a);
    }
}

inline std::vector<glm::vec3> BuildColliderDebugGeometry(
    const std::vector<std::shared_ptr<GameObject>>& gameObjects)
{
    std::vector<glm::vec3> vertices;

    for (const auto& object : gameObjects)
    {
        if (!object)
            continue;

        for (const auto& component : object->GetComponents())
        {
            auto* collider = dynamic_cast<Collider*>(component.get());

            if (!collider || !collider->Shape)
                continue;

            glm::mat4 objectTransform =
                glm::translate(
                    glm::mat4(1.0f),
                    object->transform.Position
                ) *
                glm::mat4_cast(object->transform.Rotation);

            glm::mat4 colliderTransform =
                objectTransform *
                glm::translate(
                    glm::mat4(1.0f),
                    collider->Bound.Position
                ) *
                glm::mat4_cast(collider->Bound.Rotation);

            // Box collider: its half-extents already include object scale.
            if (auto* box = dynamic_cast<BoxCollider*>(collider))
            {
                auto* shape =
                    dynamic_cast<rp3d::BoxShape*>(box->Shape);

                if (!shape)
                    continue;

                AddBoxWireframe(
                    vertices,
                    colliderTransform,
                    glm::vec3(
                        shape->getHalfExtents().x,
                        shape->getHalfExtents().y,
                        shape->getHalfExtents().z
                    )
                );
            }
            // Sphere collider: its radius already includes object scale.
            else if (auto* sphere =
                dynamic_cast<SphereCollider*>(collider))
            {
                auto* shape =
                    dynamic_cast<rp3d::SphereShape*>(sphere->Shape);

                if (!shape)
                    continue;

                AddSphereWireframe(
                    vertices,
                    colliderTransform,
                    shape->getRadius()
                );
            }
            // Convex collider: draw the source mesh as a diagnostic.
            else if (auto* convex =
                dynamic_cast<ConvexCollider*>(collider))
            {
                glm::vec3 scale =
                    convex->Bound.Scale * object->transform.Scale;

                glm::mat4 meshTransform =
                    colliderTransform *
                    glm::scale(glm::mat4(1.0f), scale);

                Model& model = convex->GetModel();

                for (const auto& mesh : model.Meshes)
                {
                    AddMeshWireframe(
                        vertices,
                        meshTransform,
                        mesh.Vertices,
                        mesh.Indices
                    );
                }
            }
            // Concave collider: draw the source triangles.
            else if (auto* concave =
                dynamic_cast<ConcaveCollider*>(collider))
            {
                glm::vec3 scale =
                    concave->Bound.Scale * object->transform.Scale;

                glm::mat4 meshTransform =
                    colliderTransform *
                    glm::scale(glm::mat4(1.0f), scale);

                Model& model = concave->GetModel();

                for (const auto& mesh : model.Meshes)
                {
                    AddMeshWireframe(
                        vertices,
                        meshTransform,
                        mesh.Vertices,
                        mesh.Indices
                    );
                }
            }
        }
    }

    return vertices;
}

