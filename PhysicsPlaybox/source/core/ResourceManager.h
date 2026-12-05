#pragma once

#include <memory>
#include <vector>
#include <string>
#include <future>

#include "renderer/Shader.h"
#include "renderer/Model.h"

class ResourceManager 
{
public:
	ResourceManager();
	~ResourceManager();

	static std::shared_ptr<Shader> LoadShader(std::string const& shaderPath);
	static std::shared_ptr<Model> LoadModel(std::string const& modelPath);
private:
	inline static std::vector<std::shared_ptr<Shader>> m_Shaders = std::vector<std::shared_ptr<Shader>>();
	inline static std::vector<std::shared_ptr<Model>> m_Models = std::vector<std::shared_ptr<Model>>();
};