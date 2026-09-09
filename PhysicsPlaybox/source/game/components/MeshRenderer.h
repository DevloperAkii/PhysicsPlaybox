#pragma once
#include "game/Component.h"
#include "renderer/Model.h"
#include "renderer/Renderer.h"

class MeshRenderer : public Component 
{
public:
	MeshRenderer(Renderer& renderer, Model& model, Shader& shader);
	~MeshRenderer();

	virtual void Init() override;
	virtual void Update() override;
private:
	Model& m_Model;
	Renderer& m_Renderer;
	Shader& m_Shader;
};