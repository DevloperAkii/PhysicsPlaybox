#include "MeshRenderer.h"
#include "core/ResourceManager.h"

MeshRenderer::MeshRenderer(Renderer& renderer, std::string modelPath, std::string shaderPath) : m_Renderer(renderer),
	m_Model(ResourceManager::LoadModel(modelPath)),
	m_Shader(ResourceManager::LoadShader(shaderPath))
{
}

MeshRenderer::~MeshRenderer()
{
}

void MeshRenderer::Init()
{

}

void MeshRenderer::Update()
{
	m_Model->UploadUniform({ UniformType::Mat4, "u_ModelMatrix", parent->transform.GetModelMatrix() });
	m_Renderer.Sumbit(*m_Model, *m_Shader);
}

void MeshRenderer::Save(nlohmann::json& data)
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
