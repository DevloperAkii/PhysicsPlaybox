#include "Scene.h"

Scene::Scene(Renderer& renderer, rp3d::PhysicsWorld* physicsWorld, rp3d::PhysicsCommon* physicsCommon) : 
	m_Renderer(renderer), m_PhysicsWorld(m_PhysicsWorld), m_PhysicsCommon(physicsCommon)
{

}
Scene::~Scene() 
{

}

std::shared_ptr<GameObject> Scene::CreateGameObject(std::string const& name)
{
	std::shared_ptr<GameObject> gameobject = std::make_shared<GameObject>(name);
	m_GameObjects.push_back(gameobject);
	return gameobject;
}

std::shared_ptr<GameObject> Scene::GetGameObjectByName(std::string const& name)
{
	for (auto gameobjects : m_GameObjects) 
	{
		if(gameobjects->name == name) return gameobjects;
	}
}

void Scene::Init()
{
	for (auto gameobject : m_GameObjects) gameobject->Init();
}

void Scene::Update()
{
	for (auto gameobject : m_GameObjects) gameobject->Update();
}

void Scene::PhysicsUpdate()
{
	for (auto gameobject : m_GameObjects) gameobject->PhysicsUpdate();
}
