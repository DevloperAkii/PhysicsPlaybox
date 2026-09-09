#include "GameObject.h"
#include "Component.h"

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

std::vector<std::shared_ptr<Component>>& GameObject::GetComponents()
{
	return m_Components;
}

