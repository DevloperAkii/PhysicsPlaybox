#include "SphereCollider.h"
#include "game/Scene.h"

SphereCollider::SphereCollider()
{

}

SphereCollider::~SphereCollider()
{

}

void SphereCollider::Init()
{
	auto scene = parent->GetAttachedScene();
	float radius = (
		(parent->transform.Scale.x * Bound.Scale.x) +
		(parent->transform.Scale.y * Bound.Scale.y) +
		(parent->transform.Scale.z * Bound.Scale.z)
	);
	radius /= 3.0f;
	Shape = scene->physicsCommon.createSphereShape(radius);
}

void SphereCollider::Update()
{

}

void SphereCollider::ImGuiRender()
{
	if (ImGui::CollapsingHeader("Sphere Collider", ImGuiTreeNodeFlags_DefaultOpen)) 
	{
		ImGui::Indent(); 
		float radius = (Bound.Scale.x + Bound.Scale.y + Bound.Scale.z) / 3.0f;
		if (ImGui::DragFloat("Collider Radius", &radius))
		{
			Bound.Scale.x = radius;
			Bound.Scale.y = radius;
			Bound.Scale.z = radius;

			ReCalculateBounds();
		};

		ImGui::Unindent();
		ImGui::Spacing();
	}
}

void SphereCollider::Save(nlohmann::ordered_json& data)
{
	data["type"] = "Sphere Collider";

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
void SphereCollider::Load(nlohmann::ordered_json& data)
{
	auto bounds_pos = data["data"]["bounds"]["position"];
	Bound.Position = { bounds_pos[0], bounds_pos[1], bounds_pos[2] };

	auto bounds_rot = data["data"]["bounds"]["rotation"];
	Bound.Rotation = { bounds_rot[3], bounds_rot[0], bounds_rot[1], bounds_rot[2] };

	auto bounds_scale = data["data"]["bounds"]["scale"];
	Bound.Scale = { bounds_scale[0], bounds_scale[1], bounds_scale[2] };
}
void SphereCollider::ReCalculateBounds()
{
	auto sphereShape = dynamic_cast<reactphysics3d::SphereShape*>(Shape);

	float radius = ((
		(parent->transform.Scale.x * Bound.Scale.x) +
		(parent->transform.Scale.y * Bound.Scale.y) +
		(parent->transform.Scale.z * Bound.Scale.z)
	));
	radius /= 3.0f;

	sphereShape->setRadius(radius);
}
