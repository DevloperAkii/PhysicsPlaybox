#pragma once
#include <vector>
#include <string>
#include <memory>
#include <iostream>

#include <reactphysics3d/reactphysics3d.h>

#include "game/GameObject.h"
#include "renderer/renderer.h"

#include "game/components/Rigidbody.h"
#include "game/components/MeshRenderer.h"

#include "game/components/collider/SphereCollider.h"
#include "game/components/collider/BoxCollider.h"
#include "game/components/collider/ConvexCollider.h"
#include "game/components/collider/ConcaveCollider.h"

#include "game/components/PlayerController.h"
#include "game/components/PlayerCamera.h"

class Scene 
{
public:
	Scene();
	~Scene();

	std::shared_ptr<GameObject> CreateGameObject(std::string const& name);
	std::shared_ptr<GameObject> DuplicateGameObject(GameObject& copyGameObject);

	void DeleteGameObject(std::string const& name);
	void DeleteGameObject();

	std::shared_ptr<GameObject> GetGameObjectByName(std::string const& name);

	void Init();
	void Update();
	void Render();
	void PhysicsUpdate(float timeStep);

	void Save(std::string path);
	void Load(std::string path);

	inline int GetGameObjectsCount() {return m_GameObjects.size();}

	std::shared_ptr<GameObject> GetCurrentSelectedGameObject();
	std::shared_ptr<GameObject> GetGameObjectByIndex(int index);

	inline std::vector<std::shared_ptr<GameObject>>& GetAllGameObjects() {return m_GameObjects;}

public:
	friend class Rigidbody;

	Renderer* renderer;

	reactphysics3d::PhysicsCommon physicsCommon;
	reactphysics3d::PhysicsWorld* physicsWorld = nullptr;

	bool play = false;

	int selectedGameobject = 0;
private:
	std::vector<std::shared_ptr<GameObject>> m_GameObjects;
	std::string m_Path;

	reactphysics3d::PhysicsWorld::WorldSettings m_Settings;
};