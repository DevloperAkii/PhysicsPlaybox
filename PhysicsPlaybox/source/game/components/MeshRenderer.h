#pragma once
#include "game/Component.h"
#include "renderer/Model.h"
#include "renderer/Renderer.h"

class MeshRenderer : public Component 
{
public:
	MeshRenderer(Renderer& renderer, std::string modelPath, std::string shaderPath);
	~MeshRenderer();

	virtual void Init() override;
	virtual void Update() override;
	virtual void Save(nlohmann::json& data) override;

	inline std::string GetModelPath() {return m_Model->m_Path;}
	inline std::string GetShaderPath() {return m_Shader->m_Path;}

	inline std::shared_ptr<Model> GetModel() {return m_Model;}
private:
	Renderer& m_Renderer;
	std::shared_ptr<Model> m_Model;
	std::shared_ptr<Shader> m_Shader;
};