#include "GameObject.h"
#include "Component.h"
#include "Scene.h"

GameObject::GameObject(std::string name) : name(name)
{
}

GameObject::~GameObject()
{
}

void GameObject::Init()
{
	for (auto& component : m_Components) component->Init();
}

void GameObject::Update()
{
	for (auto& component : m_Components) component->Update();
}

void GameObject::PhysicsUpdate()
{
	for (auto& component : m_Components) component->PhysicsUpdate();
}

void GameObject::Save(nlohmann::ordered_json& data)
{
	nlohmann::ordered_json obj_json;

	obj_json["name"] = name;
	obj_json["transform"]["position"] = 
	{
		transform.Position.x,
		transform.Position.y,
		transform.Position.z 
	};
	obj_json["transform"]["rotation"] = 
	{ 
		transform.Rotation.x,
		transform.Rotation.y,
		transform.Rotation.z,
		transform.Rotation.w 
	};
	obj_json["transform"]["scale"] = 
	{ 
		transform.Scale.x,
		transform.Scale.y,
		transform.Scale.z
	};



	obj_json["components"] = nlohmann::ordered_json::array();
	for (auto& component : m_Components)
	{
		nlohmann::json comp_json;
		component->Save(comp_json);

		obj_json["components"].push_back(comp_json); // Appends cleanly to the array list
	}


	data["GameObjects"].push_back(obj_json);
}


std::vector<std::shared_ptr<Component>>& GameObject::GetComponents()
{
	return m_Components;
}

Scene* GameObject::GetAttachedScene()
{
	return m_AttachedScene;
}

