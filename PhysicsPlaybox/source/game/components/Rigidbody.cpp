#include "Rigidbody.h"
#include "game/Scene.h"

#include <print>

Rigidbody::Rigidbody() 
{
}

Rigidbody::~Rigidbody()
{
	auto scene = parent->GetAttachedScene();
	auto physicsWorld = scene->physicsWorld;
	physicsWorld->destroyRigidBody(m_Rigidbody);
}

void Rigidbody::Init()
{
	auto scene = parent->GetAttachedScene();
	auto physicsWorld = scene->physicsWorld;

	reactphysics3d::Vector3 pos =
	{
		parent->transform.Position.x,
		parent->transform.Position.y,
		parent->transform.Position.z
	};

	reactphysics3d::Quaternion rot =
	{
		parent->transform.Rotation.x,
		parent->transform.Rotation.y,
		parent->transform.Rotation.z,
		parent->transform.Rotation.w
	};

	reactphysics3d::Transform transform(pos, rot);
	m_Rigidbody = physicsWorld->createRigidBody(transform);

	m_Rigidbody->setType(m_BodyType);

	m_Rigidbody->setIsDebugEnabled(true);

	for (auto& component : parent->GetComponents())
	{
		Collider* collider = dynamic_cast<Collider*>(component.get());
		if (collider && collider->Shape)
		{
			reactphysics3d::Vector3 pos =
			{
				collider->Bound.Position.x,
				collider->Bound.Position.y,
				collider->Bound.Position.z
			};

			reactphysics3d::Quaternion rot =
			{
				collider->Bound.Rotation.x,
				collider->Bound.Rotation.y,
				collider->Bound.Rotation.z,
				collider->Bound.Rotation.w
			};
			reactphysics3d::Transform transform = reactphysics3d::Transform(pos, rot);
			m_Rigidbody->addCollider(collider->Shape, transform);
			m_Collider = collider;
		}
	}
	m_Rigidbody->setIsDebugEnabled(true);
}

void Rigidbody::Update()
{
}

void Rigidbody::ImGuiRender()
{
	// Creates a native, clickable header bar. Everything inside the 'if' only draws if expanded.
	if (ImGui::CollapsingHeader("Rigidbody", ImGuiTreeNodeFlags_DefaultOpen))
	{
		ImGui::Indent(); // Indent contents slightly for a clean hierarchy

		const char* items[] = { "Static", "Dynamic", "Kinematic" };
		const char* combo_preview_value = items[m_CurrentBodyTypeIndex];
		bool typeChanged = false;

		if (ImGui::BeginCombo("Body Type", combo_preview_value))
		{
			for (int n = 0; n < IM_ARRAYSIZE(items); n++) {
				const bool is_selected = (m_CurrentBodyTypeIndex == n);
				if (ImGui::Selectable(items[n], is_selected)) {
					m_CurrentBodyTypeIndex = n;
					typeChanged = true;
				}
				if (is_selected) ImGui::SetItemDefaultFocus();
			}
			ImGui::EndCombo();
		}

		if (typeChanged)
		{
			switch (m_CurrentBodyTypeIndex)
			{
			case 0: m_BodyType = rp3d::BodyType::STATIC; break;
			case 1: m_BodyType = rp3d::BodyType::DYNAMIC; break;
			case 2: m_BodyType = rp3d::BodyType::KINEMATIC; break;
			}
			m_Rigidbody->setType(m_BodyType);
		}

		ImGui::Unindent();
		ImGui::Spacing();
	}
}



void Rigidbody::PhysicsUpdate()
{
	if (!m_Rigidbody) 
	{
		return;
	}

	const reactphysics3d::Transform& rigidbodyTransform = m_Rigidbody->getTransform();
	Transform& transform = parent->transform;

	// Sync Position
	const reactphysics3d::Vector3& pos = rigidbodyTransform.getPosition();
	transform.Position = glm::vec3(pos.x, pos.y, pos.z);

	// Sync Rotation (GLM constructor reads w, x, y, z layout context)
	const reactphysics3d::Quaternion& rot = rigidbodyTransform.getOrientation();
	transform.Rotation = glm::quat(rot.w, rot.x, rot.y, rot.z);
}

void Rigidbody::SetPosition(glm::vec3 newPosition)
{
	m_RigidbodyLocalPosition = newPosition;
	reactphysics3d::Vector3 pos =
	{
		m_RigidbodyLocalPosition.x,
		m_RigidbodyLocalPosition.y,
		m_RigidbodyLocalPosition.z,
	};
	reactphysics3d::Quaternion rot =
	{
		m_RigidbodyLocalRotation.x,
		m_RigidbodyLocalRotation.y,
		m_RigidbodyLocalRotation.z,
		m_RigidbodyLocalRotation.w,
	};
	m_Rigidbody->setTransform(reactphysics3d::Transform(pos, rot));
}

void Rigidbody::SetRotation(glm::quat newRotation)
{
	m_RigidbodyLocalRotation = newRotation;
	reactphysics3d::Vector3 pos =
	{
		m_RigidbodyLocalPosition.x,
		m_RigidbodyLocalPosition.y,
		m_RigidbodyLocalPosition.z,
	};
	reactphysics3d::Quaternion rot =
	{
		m_RigidbodyLocalRotation.x,
		m_RigidbodyLocalRotation.y,
		m_RigidbodyLocalRotation.z,
		m_RigidbodyLocalRotation.w,
	};
	m_Rigidbody->setTransform(reactphysics3d::Transform(pos, rot));
}

void Rigidbody::SetGravity(bool gravity)
{
	m_Rigidbody->enableGravity(gravity);
}

void Rigidbody::Save(nlohmann::ordered_json& data)
{
	data["type"] = "Rigidbody";

	switch (m_BodyType)
	{
	case rp3d::BodyType::STATIC:
		data["data"]["body_type"] = "Static";
		break;
	case rp3d::BodyType::KINEMATIC:
		data["data"]["body_type"] = "Kinematic";
		break;
	case rp3d::BodyType::DYNAMIC:
		data["data"]["body_type"] = "Dynamic";
		break;
	}

}

void Rigidbody::Load(nlohmann::ordered_json& data)
{
	std::string bodytype = data["data"].value("body_type", "Static");
	rp3d::BodyType rb_enum_type = rp3d::BodyType::STATIC; // Renamed to avoid collision

	if (bodytype == "Static")	 rb_enum_type = rp3d::BodyType::STATIC;
	if (bodytype == "Kinematic")  rb_enum_type = rp3d::BodyType::KINEMATIC;
	if (bodytype == "Dynamic")	 rb_enum_type = rp3d::BodyType::DYNAMIC;

	m_BodyType = rb_enum_type;
}

