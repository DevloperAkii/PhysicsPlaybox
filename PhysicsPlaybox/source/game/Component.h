#pragma once
#include <vector>
#include <memory>
#include <nlohmann/json.hpp>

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
	virtual void ImGuiRender() {};

	virtual void Save(nlohmann::ordered_json& data) = 0;
	virtual void Load(nlohmann::ordered_json& data) = 0;

	virtual void PhysicsUpdate() {};
	virtual void OnComponentAdd(Component& component) {};
public:
	GameObject* parent = nullptr;
};
