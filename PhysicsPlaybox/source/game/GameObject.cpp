#include "GameObject.h"
#include "Component.h"
#include "Scene.h"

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

void GameObject::Save(nlohmann::ordered_json& data)
{
	nlohmann::ordered_json obj_json;

	obj_json["name"] = name;
	obj_json["transform"]["position"] = 
	{
		transform.Position.x,
		transform.Position.y,
		transform.Position.z 
	};
	obj_json["transform"]["rotation"] = 
	{ 
		transform.Rotation.x,
		transform.Rotation.y,
		transform.Rotation.z,
		transform.Rotation.w 
	};
	obj_json["transform"]["scale"] = 
	{ 
		transform.Scale.x,
		transform.Scale.y,
		transform.Scale.z
	};



	obj_json["components"] = nlohmann::ordered_json::array();
	for (auto& component : m_Components)
	{
		nlohmann::ordered_json comp_json;
		component->Save(comp_json);

		obj_json["components"].push_back(comp_json); // Appends cleanly to the array list
	}


	data["GameObjects"].push_back(obj_json);
}

void GameObject::Load(nlohmann::ordered_json& obj_json)
{
	// 2. Re-hydrate the transform data fields
	auto pos = obj_json["transform"]["position"];
	transform.Position = { pos[0], pos[1], pos[2] };

	auto rot = obj_json["transform"]["rotation"];
	transform.Rotation = { rot[3], rot[0], rot[1], rot[2] };

	auto sca = obj_json["transform"]["scale"];
	transform.Scale = { sca[0], sca[1], sca[2] };

	if (obj_json.contains("components"))
	{
		for (auto& comp_json : obj_json["components"])
		{
			// Read structural identities
			if (comp_json.contains("type") || comp_json.contains("name"))
			{
				std::string type = comp_json.value("type", comp_json.value("name", ""));

				// STEP 1 & 2 COMBINED FOR EACH TYPE:
				if		(type == "Rigidbody"		)	AddComponent<Rigidbody>()->Load(comp_json);
				else if (type == "Mesh Renderer"	)	AddComponent<MeshRenderer>()->Load(comp_json);
				else if (type == "Box Collider"		)	AddComponent<BoxCollider>()->Load(comp_json);
				else if (type == "Sphere Collider"	)	AddComponent<SphereCollider>()->Load(comp_json);
				else if (type == "Convex Collider"	)	AddComponent<ConvexCollider>()->Load(comp_json);
				else if (type == "Concave Collider"	)	AddComponent<ConcaveCollider>()->Load(comp_json);
				else if (type == "Player Controller")	AddComponent<PlayerController>()->Load(comp_json);
				else if (type == "Player Camera"	)	AddComponent<PlayerCamera>()->Load(comp_json);
			}
		}
	}
}

std::vector<std::shared_ptr<Component>>& GameObject::GetComponents()
{
	return m_Components;
}

Scene* GameObject::GetAttachedScene()
{
	return m_AttachedScene;
}

