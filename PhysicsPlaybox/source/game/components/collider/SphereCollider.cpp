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
