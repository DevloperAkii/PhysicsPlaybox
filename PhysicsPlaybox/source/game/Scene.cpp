#include "Scene.h"
#include "core/ResourceManager.h"

#include <random>
#include <print>

Scene::Scene() 
{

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

		duplicate->AddComponent<MeshRenderer>(*renderer, modelPath, shaderPath);

		// Note: If you have modified custom uniforms at runtime, you would also 
		// need to iterate and re-upload them here, similar to your Load logic.
	}

	// Box Collider
	if (auto box = copyGameObject.GetComponent<BoxCollider>())
	{
		duplicate->AddComponent<BoxCollider>(physicsCommon);
		if (auto dupBox = duplicate->GetComponent<BoxCollider>())
		{
			dupBox->Bound = box->Bound;
		}
	}

	// Sphere Collider
	if (auto sphere = copyGameObject.GetComponent<SphereCollider>())
	{
		duplicate->AddComponent<SphereCollider>(physicsCommon);
		if (auto dupSphere = duplicate->GetComponent<SphereCollider>())
		{
			dupSphere->Bound = sphere->Bound;
		}
	}

	if (auto convex = copyGameObject.GetComponent<ConvexCollider>())
	{
		duplicate->AddComponent<ConvexCollider>(physicsCommon, convex->GetModel());
		if (auto dupConvex = duplicate->GetComponent<ConvexCollider>())
		{
			dupConvex->Bound = convex->Bound;
		}
	}

	if (auto concave = copyGameObject.GetComponent<ConcaveCollider>())
	{
		duplicate->AddComponent<ConcaveCollider>(physicsCommon, concave->GetModel());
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
		duplicate->AddComponent<Rigidbody>(physicsWorld, rb->GetBodyType());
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

void Scene::DeleteGameObject(int index)
{
	if (index >= 0 && index < m_GameObjects.size())
	{
		m_GameObjects.erase(m_GameObjects.begin() + index);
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
	for (auto gameobject : m_GameObjects) gameobject->Update();
}

void Scene::PhysicsUpdate()
{
	for (auto gameobject : m_GameObjects) gameobject->PhysicsUpdate();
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
	std::println("--------------------------------Scene Saved--------------------------------");
}

void Scene::Load(std::string path)
{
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
	for (const auto& obj_json : root_data["GameObjects"])
	{
		// 1. Recreate the bare GameObject shell
		std::string name = obj_json["name"];
		auto gameobject = CreateGameObject(name);

		// 2. Re-hydrate the transform data fields
		auto pos = obj_json["transform"]["position"];
		gameobject->transform.Position = { pos[0], pos[1], pos[2] };

		auto rot = obj_json["transform"]["rotation"];
		gameobject->transform.Rotation = { rot[3], rot[0], rot[1], rot[2] };

		auto sca = obj_json["transform"]["scale"];
		gameobject->transform.Scale = { sca[0], sca[1], sca[2] };

		// 3. Reconstruct the components array
		if (obj_json.contains("components"))
		{
			for (const auto& comp_json : obj_json["components"])
			{
				// Read structural identities
				if (comp_json.contains("type") || comp_json.contains("name"))
				{
					std::string type = comp_json.value("type", comp_json.value("name", ""));

					// STEP 1 & 2 COMBINED FOR EACH TYPE:
					if (type == "Rigidbody")
					{
						std::string bodytype = comp_json["data"].value("body_type", "Static");
						rp3d::BodyType rb_enum_type = rp3d::BodyType::STATIC; // Renamed to avoid collision

						if (bodytype == "Static")	 rb_enum_type = rp3d::BodyType::STATIC;
						if (bodytype == "Kinematic")  rb_enum_type = rp3d::BodyType::KINEMATIC;
						if (bodytype == "Dynamic")	 rb_enum_type = rp3d::BodyType::DYNAMIC;

						gameobject->AddComponent<Rigidbody>(physicsWorld, rb_enum_type);
					}
					else if (type == "Mesh Renderer")
					{
						// Extract constructor dependency identifiers first!
						std::string model_name = comp_json["data"].value("model path", "");
						std::string shader_name = comp_json["data"].value("shader path", "");

						// Sanity check log so you can track issues without crashing
						if (model_name.empty() || shader_name.empty()) {
							std::println("Warning: Mesh Renderer paths are missing in JSON for object: {}", name);
						}
						auto model = ResourceManager::LoadModel(model_name);

						if (comp_json["data"].contains("unifroms"))
						{
							for (const auto& uniform_json : comp_json["data"]["unifroms"])
							{
								std::string name = uniform_json["name"];
								std::string uniformTypeName = uniform_json["type"];

								UniformType uniformType = UniformData::GetTypeByString(uniformTypeName);
								auto value_data = uniform_json["value"];

								UniformValue value;

								if (uniformTypeName == "Int")
								{
									value = (int)value_data[0];
								}
								else if (uniformTypeName == "Float")
								{
									value = (float)value_data[0];
								}
								else if (uniformTypeName == "Vec2")
								{
									value = glm::vec2(value_data[0], value_data[1]);
								}
								else if (uniformTypeName == "Vec3")
								{
									value = glm::vec3(value_data[0], value_data[1], value_data[2]);
								}
								else if (uniformTypeName == "Vec4")
								{
									value = glm::vec4(value_data[0], value_data[1], value_data[2], value_data[3]);
								}
								else if (uniformTypeName == "Mat4")
								{
									value = glm::mat4
									(
										(float)value_data[0], (float)value_data[1], (float)value_data[2], (float)value_data[3],
										(float)value_data[4], (float)value_data[5], (float)value_data[6], (float)value_data[7],
										(float)value_data[8], (float)value_data[9], (float)value_data[10], (float)value_data[11],
										(float)value_data[12], (float)value_data[13], (float)value_data[14], (float)value_data[15]
									);
								}
								model->UploadUniform({ uniformType, name, value });
							}
						}

						// Inject into constructor safely!
						gameobject->AddComponent<MeshRenderer>(*renderer, model_name, shader_name);
					}
					else if (type == "Box Collider")
					{
						gameobject->AddComponent<BoxCollider>(physicsCommon);
						auto boxCollider = gameobject->GetComponent<BoxCollider>();

						auto bounds_pos = comp_json["data"]["bounds"]["position"];
						boxCollider->Bound.Position = { bounds_pos[0], bounds_pos[1], bounds_pos[2] };

						auto bounds_rot = comp_json["data"]["bounds"]["rotation"];
						boxCollider->Bound.Rotation = { bounds_rot[3], bounds_rot[0], bounds_rot[1], bounds_rot[2] };

						auto bounds_scale = comp_json["data"]["bounds"]["scale"];
						boxCollider->Bound.Scale = { bounds_scale[0], bounds_scale[1], bounds_scale[2] };
					}
					else if (type == "Sphere Collider")
					{
						gameobject->AddComponent<SphereCollider>(physicsCommon);
						auto sphereCollider = gameobject->GetComponent<SphereCollider>();

						auto bounds_pos = comp_json["data"]["bounds"]["position"];
						sphereCollider->Bound.Position = { bounds_pos[0], bounds_pos[1], bounds_pos[2] };

						auto bounds_rot = comp_json["data"]["bounds"]["rotation"];
						sphereCollider->Bound.Rotation = { bounds_rot[3], bounds_rot[0], bounds_rot[1], bounds_rot[2] };

						auto bounds_scale = comp_json["data"]["bounds"]["scale"];
						sphereCollider->Bound.Scale = { bounds_scale[0], bounds_scale[1], bounds_scale[2] };
					}
					else if (type == "Convex Collider")
					{
						std::string modelPath =
							comp_json["data"].value("model path", "");

						if (modelPath.empty())
						{
							std::println(
								"Warning: Convex Collider model path missing for object: {}",
								name
							);
							continue;
						}

						auto model = ResourceManager::LoadModel(modelPath);

						if (!model)
						{
							std::println(
								"Warning: Failed to load Convex Collider model: {}",
								modelPath
							);
							continue;
						}

						auto collider = gameobject->AddComponent<ConvexCollider>(
							physicsCommon, *model
						);

						auto boundsPos = comp_json["data"]["bounds"]["position"];
						collider->Bound.Position = {
							boundsPos[0], boundsPos[1], boundsPos[2]
						};

						auto boundsRot = comp_json["data"]["bounds"]["rotation"];
						collider->Bound.Rotation = {
							boundsRot[3], boundsRot[0],
							boundsRot[1], boundsRot[2]
						};

						auto boundsScale = comp_json["data"]["bounds"]["scale"];
						collider->Bound.Scale = {
							boundsScale[0], boundsScale[1], boundsScale[2]
						};
					}
					else if (type == "Concave Collider")
					{
						std::string modelPath =
							comp_json["data"].value("model path", "");

						if (modelPath.empty())
						{
							std::println(
								"Warning: Concave Collider model path missing for object: {}",
								name
							);
							continue;
						}

						auto model = ResourceManager::LoadModel(modelPath);

						if (!model)
						{
							std::println(
								"Warning: Failed to load Concave Collider model: {}",
								modelPath
							);
							continue;
						}

						auto collider = gameobject->AddComponent<ConcaveCollider>(
							physicsCommon, *model
						);

						auto boundsPos = comp_json["data"]["bounds"]["position"];
						collider->Bound.Position = {
							boundsPos[0], boundsPos[1], boundsPos[2]
						};

						auto boundsRot = comp_json["data"]["bounds"]["rotation"];
						collider->Bound.Rotation = {
							boundsRot[3], boundsRot[0],
							boundsRot[1], boundsRot[2]
						};

						auto boundsScale = comp_json["data"]["bounds"]["scale"];
						collider->Bound.Scale = {
							boundsScale[0], boundsScale[1], boundsScale[2]
						};
					}
					else if (type == "Player Controller")
					{
						gameobject->AddComponent<PlayerController>();
					}
					else if (type == "Player Camera")
					{
						gameobject->AddComponent<PlayerCamera>();
					}
				}
			}
		}
	}
	std::println("--------------------------------Scene Loaded--------------------------------");
}
