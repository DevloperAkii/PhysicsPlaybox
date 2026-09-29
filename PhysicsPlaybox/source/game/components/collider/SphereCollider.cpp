#include "SphereCollider.h"

SphereCollider::SphereCollider(reactphysics3d::PhysicsCommon* physicsCommon) : m_PhysicsCommon(physicsCommon)
{

}

SphereCollider::~SphereCollider()
{

}

void SphereCollider::Init()
{
	glm::vec3 scale = parent->transform.Scale * Bound.Scale;
	float radius = (scale.x + scale.y + scale.z) / 3.0f;
	Shape = m_PhysicsCommon->createSphereShape(radius);
}

void SphereCollider::Update()
{

}

void SphereCollider::Save(nlohmann::json& data)
{
	data["type"] = "Sphere Collider";

	data["data"]["bounds"]["position"] =
	{
		Bound.Position.x,
		Bound.Position.y,
		Bound.Position.z
	};
	data["data"]["bounds"]["rotation"] =
	{
		Bound.Rotation.x,
		Bound.Rotation.y,
		Bound.Rotation.z,
		Bound.Rotation.w
	};
	data["data"]["bounds"]["scale"] =
	{
		Bound.Scale.x,
		Bound.Scale.y,
		Bound.Scale.z
	};
}
