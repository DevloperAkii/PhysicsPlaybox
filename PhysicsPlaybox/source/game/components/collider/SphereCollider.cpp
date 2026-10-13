#include "SphereCollider.h"

SphereCollider::SphereCollider(reactphysics3d::PhysicsCommon* physicsCommon) : m_PhysicsCommon(physicsCommon)
{

}

SphereCollider::~SphereCollider()
{

}

void SphereCollider::Init()
{
	float radius = (
		(parent->transform.Scale.x * Bound.Scale.x) +
		(parent->transform.Scale.y * Bound.Scale.y) +
		(parent->transform.Scale.z * Bound.Scale.z)
	);
	radius /= 3.0f;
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
void SphereCollider::ReCalculateBounds()
{
	auto sphereShape = dynamic_cast<reactphysics3d::SphereShape*>(Shape);

	float radius = ((
		(parent->transform.Scale.x * Bound.Scale.x) +
		(parent->transform.Scale.y * Bound.Scale.y) +
		(parent->transform.Scale.z * Bound.Scale.z)
	));
	radius /= 3.0f;

	sphereShape->setRadius(radius);
}
