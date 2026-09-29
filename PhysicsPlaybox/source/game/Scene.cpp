#include "Scene.h"
#include "core/ResourceManager.h"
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
	if (!file.is_open())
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
				std::string type = comp_json.value("type", comp_json.value("name", ""));

				// STEP 1 & 2 COMBINED FOR EACH TYPE:
				if (type == "Rigidbody")
				{
					std::string bodytype = comp_json["data"].value("body_type", "Static");
					rp3d::BodyType rb_enum_type = rp3d::BodyType::STATIC; // Renamed to avoid collision

					if (bodytype == "Static")	 rb_enum_type = rp3d::BodyType::STATIC;
					if (bodytype == "Kinematic")  rb_enum_type = rp3d::BodyType::KINEMATIC;
					if (bodytype == "Dynamic")	 rb_enum_type = rp3d::BodyType::DYNAMIC;

					gameobject->AddComponet<Rigidbody>(physicsWorld, rb_enum_type);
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
									(float)value_data[0]   , (float)value_data[1]   , (float)value_data[2]   , (float)value_data[3]  ,
									(float)value_data[4]   , (float)value_data[5]   , (float)value_data[6]   , (float)value_data[7]  ,
									(float)value_data[8]   , (float)value_data[9]   , (float)value_data[10]  , (float)value_data[11] ,
									(float)value_data[12]  , (float)value_data[13]  , (float)value_data[14]  , (float)value_data[15]
								);
							}
							model->UploadUniform({ uniformType, name, value });
						}
					}

					// Inject into constructor safely!
					gameobject->AddComponet<MeshRenderer>(*renderer, model_name, shader_name);
				}
				else if (type == "Box Collider")
				{
					gameobject->AddComponet<BoxCollider>(physicsCommon);
					auto boxCollider = gameobject->GetComponent<BoxCollider>();

					auto bounds_pos		= comp_json["data"]["bounds"]["position"];
					boxCollider->Bound.Position = { bounds_pos[0], bounds_pos[1], bounds_pos[2] };

					auto bounds_rot		= comp_json["data"]["bounds"]["rotation"];
					boxCollider->Bound.Rotation = { bounds_rot[3], bounds_rot[0], bounds_rot[1], bounds_rot[2]};

					auto bounds_scale	= comp_json["data"]["bounds"]["scale"];
					boxCollider->Bound.Scale = { bounds_scale[0], bounds_scale[1], bounds_scale[2] };

				}
				else if (type == "Sphere Collider")
				{
					gameobject->AddComponet<SphereCollider>(physicsCommon);
					auto sphereCollider = gameobject->GetComponent<SphereCollider>();

					auto bounds_pos = comp_json["data"]["bounds"]["position"];
					sphereCollider->Bound.Position = { bounds_pos[0], bounds_pos[1], bounds_pos[2] };

					auto bounds_rot = comp_json["data"]["bounds"]["rotation"];
					sphereCollider->Bound.Rotation = { bounds_rot[3], bounds_rot[0], bounds_rot[1], bounds_rot[2] };

					auto bounds_scale = comp_json["data"]["bounds"]["scale"];
					sphereCollider->Bound.Scale = { bounds_scale[0], bounds_scale[1], bounds_scale[2] };
				}
			}
		}
	}
	std::println("--------------------------------Scene Loaded--------------------------------");
}
