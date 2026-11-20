#include "Scene.h"
#include "core/ResourceManager.h"

#include "core/Input.h"

#include <random>
#include <print>

Scene::Scene() 
{
	m_Settings.defaultVelocitySolverNbIterations = 8;
	m_Settings.isSleepingEnabled = true;
	m_Settings.gravity = reactphysics3d::Vector3(0, -9.81, 0);
	physicsWorld = physicsCommon.createPhysicsWorld(m_Settings);

}
Scene::~Scene() 
{

}

std::shared_ptr<GameObject> Scene::CreateGameObject(std::string const& name)
{
	std::shared_ptr<GameObject> gameobject = std::make_shared<GameObject>(name);
	gameobject->m_AttachedScene = this;
	m_GameObjects.push_back(gameobject);
	return gameobject;
}

std::shared_ptr<GameObject> Scene::DuplicateGameObject(GameObject& copyGameObject)
{
	// 1. Create a new GameObject shell with a modified name
	std::string duplicateName = copyGameObject.name + "_Copy";
	auto duplicate = CreateGameObject(duplicateName);

	// 1. Obtain a random seed from the hardware
	std::random_device rd;

	// 2. Initialize the Standard mersenne_twister_engine with the seed
	std::mt19937 gen(rd());

	float min = -0.2f;
	float max =  0.2f;
	std::uniform_real_distribution<float> dis(min, max);

	float offset = dis(gen);

	// 2. Copy the transform data
	duplicate->transform.Position = glm::vec3
	(
		copyGameObject.transform.Position.x + offset,
		copyGameObject.transform.Position.y + offset,
		copyGameObject.transform.Position.z + offset
	);

	duplicate->transform.Rotation = copyGameObject.transform.Rotation;
	duplicate->transform.Scale = copyGameObject.transform.Scale;

	// 3. Duplicate individual components if they exist on the source object

	// Mesh Renderer
	if (auto mesh = copyGameObject.GetComponent<MeshRenderer>())
	{
		// Assuming your MeshRenderer exposes its paths via getters: GetModelPath() and GetShaderPath()
		std::string modelPath = mesh->GetModelPath();
		std::string shaderPath = mesh->GetShaderPath();

		auto meshRenderer = duplicate->AddComponent<MeshRenderer>();

		meshRenderer->SetModel(modelPath);
		meshRenderer->SetShader(shaderPath);

		// Note: If you have modified custom uniforms at runtime, you would also 
		// need to iterate and re-upload them here, similar to your Load logic.
	}

	// Box Collider
	if (auto box = copyGameObject.GetComponent<BoxCollider>())
	{
		duplicate->AddComponent<BoxCollider>();
		if (auto dupBox = duplicate->GetComponent<BoxCollider>())
		{
			dupBox->Bound = box->Bound;
		}
	}

	// Sphere Collider
	if (auto sphere = copyGameObject.GetComponent<SphereCollider>())
	{
		duplicate->AddComponent<SphereCollider>();
		if (auto dupSphere = duplicate->GetComponent<SphereCollider>())
		{
			dupSphere->Bound = sphere->Bound;
		}
	}

	if (auto convex = copyGameObject.GetComponent<ConvexCollider>())
	{
		duplicate->AddComponent<ConvexCollider>()->SetModel(&convex->GetModel());
		if (auto dupConvex = duplicate->GetComponent<ConvexCollider>())
		{
			dupConvex->Bound = convex->Bound;

		}
	}

	if (auto concave = copyGameObject.GetComponent<ConcaveCollider>())
	{
		duplicate->AddComponent<ConcaveCollider>()->SetModel(&concave->GetModel());
		if (auto dupConcave = duplicate->GetComponent<ConcaveCollider>())
		{
			dupConcave->Bound = concave->Bound;
		}
	}

	// Rigidbody
	if (auto rb = copyGameObject.GetComponent<Rigidbody>())
	{
		// Assuming you can read the body type from the existing component, or fallback to STATIC
		// You might need to add a getter to your Rigidbody class like rb->GetBodyType()
		duplicate->AddComponent<Rigidbody>()->SetBodyType(rb->GetBodyType());
	}

	// Player Controller
	if (auto pc = copyGameObject.GetComponent<PlayerController>())
	{
		duplicate->AddComponent<PlayerController>();
	}

	// Player Camera
	if (auto cam = copyGameObject.GetComponent<PlayerCamera>())
	{
		duplicate->AddComponent<PlayerCamera>();
	}

	return duplicate;
}


void Scene::DeleteGameObject(std::string const& name)
{
	for (auto it = m_GameObjects.begin(); it != m_GameObjects.end(); ++it)
	{
		if ((*it)->name == name)
		{
			m_GameObjects.erase(it);
		}
	}
}

void Scene::DeleteGameObject()
{
	if (selectedGameobject >= 0 && selectedGameobject < m_GameObjects.size())
	{
		m_GameObjects.erase(m_GameObjects.begin() + selectedGameobject);
	}
}

std::shared_ptr<GameObject> Scene::GetGameObjectByName(std::string const& name)
{
	for (auto gameobjects : m_GameObjects) 
	{
		if(gameobjects->name == name) return gameobjects;
	}
	return nullptr;
}

void Scene::Init()
{
	for (auto gameobject : m_GameObjects) gameobject->Init();
}

void Scene::Update()
{
	if (Input::IsKeyHold(Keycode::KEY_LEFT_CONTROL)) {
		if (!play && Input::IsKeyPressedCurrentFrame(Keycode::KEY_S)) Save(m_Path);
		if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_D))
		{
			auto gameobject = m_GameObjects[selectedGameobject];
			if (auto gameobject = m_GameObjects[selectedGameobject]) {
				auto duplicateGameObject = DuplicateGameObject(*gameobject);
				duplicateGameObject->Init();
				selectedGameobject = m_GameObjects.size() - 1;
			}
		}
	}
	for (auto gameobject : m_GameObjects) gameobject->Update();

	if(play)
		Input::CaptureCursor(Input::IsKeyHold(Keycode::KEY_ESCAPE) ? false : true);
}

void Scene::Render()
{
	for (auto gameobject : m_GameObjects) 
	{
		if (auto meshRenderer = gameobject->GetComponent<MeshRenderer>()) 
		{
			meshRenderer->Render();
		}
	}
}

void Scene::PhysicsUpdate(float timeStep)
{
	if (play) 
	{
		physicsWorld->update(timeStep);
		for (auto gameobject : m_GameObjects) gameobject->PhysicsUpdate();
	}
}

void Scene::Save(std::string path)
{
	if (m_Path.empty()) m_Path = path;
	std::ofstream file(m_Path);

	if (!file.is_open())
	{
		std::println("Can't Open File {}", path);
		return;
	}

	nlohmann::ordered_json root_data;
	root_data["GameObjects"] = nlohmann::ordered_json::array();
	for (auto gameobject : m_GameObjects) 
		gameobject->Save(root_data);

	file << root_data.dump(4);
	std::println("Scene Saved At Path : {}", m_Path);
}

void Scene::Load(std::string path)
{
	if (m_Path.empty()) m_Path = path;
	std::ifstream file(path);

	if (std::filesystem::is_empty(path) || !file.is_open())
	{
		std::println("Can't Open File for loading: {}", path);
		return;
	}

	nlohmann::ordered_json root_data;
	file >> root_data;

	// Clear current scene data before reconstructing
	m_GameObjects.clear();

	if (!root_data.contains("GameObjects")) return;
	for (auto& obj_json : root_data["GameObjects"])
	{
		// 1. Recreate the bare GameObject shell
		std::string name = obj_json["name"];
		auto gameobject = CreateGameObject(name);

		gameobject->Load(obj_json);
	}
	std::println("--------------------------------Scene Loaded--------------------------------");
}

std::shared_ptr<GameObject> Scene::GetCurrentSelectedGameObject()
{
	if (selectedGameobject >= 0 && selectedGameobject < m_GameObjects.size())
	{
		return m_GameObjects[selectedGameobject];
	}
	return nullptr;
}

std::shared_ptr<GameObject> Scene::GetGameObjectByIndex(int index)
{
	if (index >= 0 && index < m_GameObjects.size())
	{
		return m_GameObjects[index];
	}
	return nullptr;
}
