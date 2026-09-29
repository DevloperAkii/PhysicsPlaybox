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
private:
	Renderer& m_Renderer;
	std::shared_ptr<Model> m_Model;
	std::shared_ptr<Shader> m_Shader;
};