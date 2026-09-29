#pragma once
#include <vector>
#include <string>
#include <memory>

#include <reactphysics3d/reactphysics3d.h>

#include "game/GameObject.h"
#include "renderer/renderer.h"

class Scene 
{
public:
	Scene(Renderer& renderer, rp3d::PhysicsWorld* physicsWorld, rp3d::PhysicsCommon* physicsCommon);
	~Scene();

	std::shared_ptr<GameObject> CreateGameObject(std::string const& name);
	std::shared_ptr<GameObject> GetGameObjectByName(std::string const& name);

	void Init();
	void Update();
	void PhysicsUpdate();
	inline std::vector<std::shared_ptr<GameObject>>& GetAllGameObjects() {return m_GameObjects;}
private:
	std::vector<std::shared_ptr<GameObject>> m_GameObjects;

	Renderer& m_Renderer;

	rp3d::PhysicsWorld* m_PhysicsWorld;
	rp3d::PhysicsCommon* m_PhysicsCommon;
};