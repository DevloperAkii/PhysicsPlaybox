#pragma once
#include "game/Component.h"
#include "renderer/Model.h"
#include "renderer/Renderer.h"

class MeshRenderer : public Component 
{
public:
	MeshRenderer();
	~MeshRenderer();

	void SetModel(std::string modelPath);
	void SetShader(std::string shaderPath);

	virtual void Init() override;
	virtual void Update() override;
	virtual void Save(nlohmann::ordered_json& data) override;
	virtual void Load(nlohmann::ordered_json& data) override;
	virtual void ImGuiRender() override;
	
	void Render();

	inline std::string GetModelPath() {return m_Model->m_Path;}
	inline std::string GetShaderPath() {return m_Shader->m_Path;}

	inline std::shared_ptr<Model> GetModel() {return m_Model;}

private:
	std::shared_ptr<Model> m_Model;
	std::shared_ptr<Shader> m_Shader;

	std::string m_CurrentFilePath = "Browse Model...";
	std::string m_CurrentShaderPath = "Browse Shader...";
};