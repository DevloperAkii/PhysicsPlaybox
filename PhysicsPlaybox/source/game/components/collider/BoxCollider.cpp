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
