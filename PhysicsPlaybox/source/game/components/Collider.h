#pragma once

#include <reactphysics3d/reactphysics3d.h>

#include "game/Component.h"

struct Bounds 
{
public:
	glm::vec3 Position = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::quat Rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
	glm::vec3 Scale    = glm::vec3(1.0f);
};

class Collider : public Component
{
public:
	Collider() {};
	virtual ~Collider() {};

	virtual void ReCalculateBounds() = 0;
public:
	Bounds Bound;
	reactphysics3d::CollisionShape* Shape = nullptr;
};