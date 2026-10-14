#pragma once
#include <vector>
#include <memory>
#include <string>
#include <nlohmann/json.hpp>

#include "Transform.h"

class Component;
class Scene;

class GameObject 
{
public:
	GameObject(std::string name);
	~GameObject();

	template<typename TComponent, typename... Args>
	TComponent* AddComponent(Args&&... args) // Added && here
	{
		std::shared_ptr<TComponent> component = std::make_shared<TComponent>(std::forward<Args>(args)...);
		component->parent = this;
		for (auto comp : m_Components) comp->OnComponentAdd(*component);
		m_Components.push_back(component);
		return component.get();

	}
	template<typename TComponent>
	TComponent* GetComponent()
	{
		for (auto& component : m_Components) {
			TComponent* comp = dynamic_cast<TComponent*>(component.get());
			if (comp != nullptr) return comp;
		}
		return nullptr;
	}

	void Init();
	void Update();
	void PhysicsUpdate();
	void Save(nlohmann::ordered_json& data);
	void Load(nlohmann::ordered_json& obj_json);
	std::vector<std::shared_ptr<Component>>& GetComponents();
	Scene* GetAttachedScene();
public:
	friend class Scene;

	std::string name;
	Transform transform;
private:
	std::vector<std::shared_ptr<Component>> m_Components;
	Scene* m_AttachedScene;
};