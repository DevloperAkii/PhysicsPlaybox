#include "ResourceManager.h"

ResourceManager::ResourceManager()
{
}

ResourceManager::~ResourceManager()
{
}

std::shared_ptr<Shader> ResourceManager::LoadShader(std::string const& shaderPath)
{
	for (auto shader : m_Shaders) 
	{
		if (shader->m_Path == shaderPath) 
			return shader;
	}
	auto shader = std::make_shared<Shader>();
	shader->Load(shaderPath);
	m_Shaders.push_back(shader);
	return shader;
}

std::shared_ptr<Model> ResourceManager::LoadModel(std::string const& modelPath)
{
	for (auto model : m_Models)
	{
		if (model->m_Path == modelPath)
			return model;
	}
	auto model = std::make_shared<Model>();
	model->Load(modelPath);
	model->Setup();
	m_Models.push_back(model);
	return model;
}
