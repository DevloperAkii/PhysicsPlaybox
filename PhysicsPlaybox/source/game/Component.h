#pragma once
#include <vector>
#include <memory>

#include "GameObject.h"

class Component
{
public:
	Component()
	{
	};
	virtual ~Component() 
	{
	};
	virtual void Init() = 0;
	virtual void Update() = 0;
	virtual void PhysicsUpdate() {};
	virtual void OnComponentAdd(Component& component) {};
public:
	GameObject* parent = nullptr;
};
