#include "BoxCollider.h"

BoxCollider::BoxCollider(reactphysics3d::PhysicsCommon* physicsCommon) : m_PhysicsCommon(physicsCommon)
{
}

BoxCollider::~BoxCollider()
{

}

void BoxCollider::Init()
{
	glm::vec3 scale = parent->transform.Scale * Bound.Scale;
	Shape = m_PhysicsCommon->createBoxShape({ scale.x, scale.y, scale.z });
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
