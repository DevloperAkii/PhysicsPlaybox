#pragma once
#include "game/Component.h"
#include "renderer/Model.h"
#include "renderer/Renderer.h"

class MeshRenderer : public Component 
{
public:
	MeshRenderer(Renderer& renderer, std::shared_ptr<Model> model, std::shared_ptr<Shader> shader);
	~MeshRenderer();

	virtual void Init() override;
	virtual void Update() override;
private:
	Renderer& m_Renderer;
	std::shared_ptr<Model> m_Model;
	std::shared_ptr<Shader> m_Shader;
};