#pragma once
#include <vector>
#include <string>
#include <memory>

#include "game/GameObject.h"

class Scene 
{
public:
	Scene();
	~Scene();

	std::shared_ptr<GameObject> CreateGameObject(std::string const& name);
	std::shared_ptr<GameObject> GetGameObjectByName(std::string const& name);

	void Init();
	void Update();
	void PhysicsUpdate();
	inline std::vector<std::shared_ptr<GameObject>>& GetAllGameObjects() {return m_GameObjects;}
private:
	std::vector<std::shared_ptr<GameObject>> m_GameObjects;
};