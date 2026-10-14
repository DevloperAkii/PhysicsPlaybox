#include "BoxCollider.h"
#include "game/Scene.h"

BoxCollider::BoxCollider()
{
}

BoxCollider::~BoxCollider()
{

}

void BoxCollider::Init()
{
	auto scene = parent->GetAttachedScene();
	Shape = scene->physicsCommon.createBoxShape
	(
		{
			parent->transform.Scale.x * Bound.Scale.x,
			parent->transform.Scale.y * Bound.Scale.y,
			parent->transform.Scale.z * Bound.Scale.z
		}
	);
}

void BoxCollider::Update()
{

}

void BoxCollider::ImGuiRender()
{
	if (ImGui::CollapsingHeader("Box Collider", ImGuiTreeNodeFlags_DefaultOpen))
	{
		ImGui::Indent();
		if (ImGui::DragFloat3("Collider Size", &Bound.Scale[0])) ReCalculateBounds();

		ImGui::Unindent();
		ImGui::Spacing();
	}
}

void BoxCollider::Save(nlohmann::ordered_json& data)
{
	data["type"] = "Box Collider";

	data["data"]["bounds"]["position"] = 
	{ 
		Bound.Position.x,
		Bound.Position.y,
		Bound.Position.z 
	};
	data["data"]["bounds"]["rotation"] = 
	{ 
		Bound.Rotation.x,
		Bound.Rotation.y,
		Bound.Rotation.z,
		Bound.Rotation.w 
	};
	data["data"]["bounds"]["scale"] = 
	{ 
		Bound.Scale.x,
		Bound.Scale.y,
		Bound.Scale.z 
	};
}

void BoxCollider::Load(nlohmann::ordered_json& data)
{
	auto bounds_pos = data["data"]["bounds"]["position"];
	Bound.Position = { bounds_pos[0], bounds_pos[1], bounds_pos[2] };

	auto bounds_rot = data["data"]["bounds"]["rotation"];
	Bound.Rotation = { bounds_rot[3], bounds_rot[0], bounds_rot[1], bounds_rot[2] };

	auto bounds_scale = data["data"]["bounds"]["scale"];
	Bound.Scale = { bounds_scale[0], bounds_scale[1], bounds_scale[2] };
}

void BoxCollider::ReCalculateBounds()
{
	auto boxShape = dynamic_cast<reactphysics3d::BoxShape*>(Shape);
	boxShape->setHalfExtents(
		{
			parent->transform.Scale.x * Bound.Scale.x,
			parent->transform.Scale.y * Bound.Scale.y,
			parent->transform.Scale.z * Bound.Scale.z 
		});
}
