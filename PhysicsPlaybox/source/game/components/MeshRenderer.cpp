#include "MeshRenderer.h"
#include "core/ResourceManager.h"
#include "game/Scene.h"

#include <nfd.hpp>

#include <print>

MeshRenderer::MeshRenderer() 
{
}

MeshRenderer::~MeshRenderer()
{
}

void MeshRenderer::SetModel(std::string modelPath)
{
	m_Model = ResourceManager::LoadModel(modelPath);
	m_CurrentFilePath = modelPath;
}

void MeshRenderer::SetShader(std::string shaderPath)
{
	m_Shader = ResourceManager::LoadShader(shaderPath);
	m_CurrentShaderPath = shaderPath;
}

void MeshRenderer::Init()
{

}

void MeshRenderer::Update()
{
}


void MeshRenderer::Save(nlohmann::ordered_json& data)
{
	data["type"] = "Mesh Renderer";

	data["data"]["model path"] = m_Model->m_Path.c_str();
	data["data"]["shader path"] = m_Shader->m_Path.c_str();

	data["data"]["unifroms"] = nlohmann::json::array();
	for (UniformData uniform : m_Model->GetUniforms()) 
	{
		nlohmann::json uniformdata;

		uniformdata["type"]  = uniform.GetTypeString().c_str();
		uniformdata["name"]  = uniform.name.c_str();

		auto type = UniformData::GetTypeByString(uniform.GetTypeString());
		switch (uniform.uniformType) 
		{
		case UniformType::Int:
			uniformdata["value"] = std::get<int>(uniform.value);
			break;
		case UniformType::Float:
			uniformdata["value"] = std::get<float>(uniform.value);
			break;
		case UniformType::Vec2:
			glm::vec2 vec2 = std::get<glm::vec2>(uniform.value);
			uniformdata["value"] = {vec2.x, vec2.y};
			break;
		case UniformType::Vec3:
			glm::vec3 vec3 = std::get<glm::vec3>(uniform.value);
			uniformdata["value"] = {vec3.x, vec3.y, vec3.z};
			break;
		case UniformType::Vec4:
			glm::vec4 vec4 = std::get<glm::vec4>(uniform.value);
			uniformdata["value"] = {vec4.x, vec4.y, vec4.z, vec4.w};
			break;
		case UniformType::Mat4:
			glm::mat4 mat4 = std::get<glm::mat4>(uniform.value);
			uniformdata["value"] = 
			{ 
				mat4[0][0], mat4[0][1], mat4[0][2], mat4[0][3], 
				mat4[1][0], mat4[1][1], mat4[1][2], mat4[1][3], 
				mat4[2][0], mat4[2][1], mat4[2][2], mat4[2][3], 
				mat4[3][0], mat4[3][1], mat4[3][2], mat4[3][3], 
			};
			break;
		}
		data["data"]["unifroms"].push_back(uniformdata);
	}
}

void MeshRenderer::Load(nlohmann::ordered_json& data)
{
	// Extract constructor dependency identifiers first!
	std::string model_path = data["data"].value("model path", "");
	std::string shader_path = data["data"].value("shader path", "");

	// Sanity check log so you can track issues without crashing
	if (model_path.empty() || shader_path.empty()) {
		std::println("Warning: Mesh Renderer paths are missing in JSON for object: {}", parent->name);
	}
	auto model = ResourceManager::LoadModel(model_path);

	if (data["data"].contains("unifroms"))
	{
		for (const auto& uniform_json : data["data"]["unifroms"])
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

	m_Model = ResourceManager::LoadModel(model_path);
	m_Shader = ResourceManager::LoadShader(shader_path);

	m_CurrentFilePath = model_path;
	m_CurrentShaderPath = shader_path;
}

void MeshRenderer::ImGuiRender()
{
	if (ImGui::CollapsingHeader("Mesh Renderer", ImGuiTreeNodeFlags_DefaultOpen))
	{
		ImGui::Indent();

		ImGui::Text("Model");
		ImGui::SameLine();

		ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.0f, 0.5f));
		if (ImGui::Button(m_CurrentFilePath.c_str(), ImVec2(-FLT_MIN, 0.0f)))
		{
			NFD::UniquePath outPath;
			nfdfilteritem_t filterItem[1] = { { "Text/Data Files", "obj" } };

			// Open native file dialog
			nfdresult_t result = NFD::OpenDialog(outPath, filterItem, 1);
			if (result == NFD_OKAY) 
			{
				std::string selectedFilePath = outPath.get();

				m_Model = ResourceManager::LoadModel(selectedFilePath);
				if (m_Model) 
				{
					m_CurrentFilePath = selectedFilePath;
				}
				else 
				{
					std::println("Model Failed to load model from selected file : {}", selectedFilePath);
					m_CurrentFilePath = "Browse Model...";
				}
			}
		}

		ImGui::Unindent();
		ImGui::Spacing();
		ImGui::PopStyleVar();
	}
}

void MeshRenderer::Render()
{
	if (!m_Model) return;
	m_Model->UploadUniform({ UniformType::Mat4, "u_ModelMatrix", parent->transform.GetModelMatrix() });

	auto renderer = parent->GetAttachedScene()->renderer;
	renderer->Sumbit(*m_Model, *m_Shader);
}
