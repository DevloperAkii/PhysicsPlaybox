#include "BoxCollider.h"

BoxCollider::BoxCollider(reactphysics3d::PhysicsCommon* physicsCommon) : m_PhysicsCommon(physicsCommon)
{
}

BoxCollider::~BoxCollider()
{

}

void BoxCollider::Init()
{
	Shape = m_PhysicsCommon->createBoxShape
	(
		{
			parent->transform.Scale.x * Bound.Scale.x,
			parent->transform.Scale.y * Bound.Scale.y,
			parent->transform.Scale.z * Bound.Scale.z
		}
	);
}

void BoxCollider::Update()
{

}

void BoxCollider::Save(nlohmann::json& data)
{
	data["type"] = "Box Collider";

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

void BoxCollider::ReCalculateBounds()
{
	auto boxShape = dynamic_cast<reactphysics3d::BoxShape*>(Shape);
	boxShape->setHalfExtents(
		{
			parent->transform.Scale.x * Bound.Scale.x,
			parent->transform.Scale.y * Bound.Scale.y,
			parent->transform.Scale.z * Bound.Scale.z 
		});
}
