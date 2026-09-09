#pragma once
#include <vector>
#include <memory>
#include <string>

#include "Transform.h"

class Component;

class GameObject 
{
public:
	GameObject(std::string name);
	~GameObject();

	template<typename TComponent, typename... Args>
	void AddComponet(Args&&... args) // Added && here
	{
		std::shared_ptr<TComponent> component = std::make_shared<TComponent>(std::forward<Args>(args)...);
		component->parent = this;
		for (auto comp : m_Components) comp->OnComponentAdd(*component);
		m_Components.push_back(std::move(component));

	}
	template<typename TComponent>
	Component* GetComponent() 
	{
		for (auto& component : m_Components) {
			TComponent* component = dynamic_cast<TComponent*>(component);
			if (component != nullptr) return component;
		}
		return nullptr;
	}

	void Init();
	void Update();
	void PhysicsUpdate();
	std::vector<std::shared_ptr<Component>>& GetComponents();
public:
	std::string name;
	Transform transform;
private:
	std::vector<std::shared_ptr<Component>> m_Components;
};