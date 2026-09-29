#include "MeshRenderer.h"

MeshRenderer::MeshRenderer(Renderer& renderer, std::shared_ptr<Model> model, std::shared_ptr<Shader> shader) : m_Model(model), m_Renderer(renderer), m_Shader(shader)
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
