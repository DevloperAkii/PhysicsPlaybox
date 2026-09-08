#pragma once
#include "renderer/Renderer.h"
#include "renderer/Framebuffer.h"
#include "renderer/Model.h"
#include "core/ViewportCamera.h"

struct CameraUniformBlock
{
	glm::mat4 ViewMatrix = glm::mat4(1.0f);
	glm::mat4 ProjectionMatrix = glm::mat4(1.0f);
};

struct alignas(16) DirectionalLight
{
	glm::vec3 Direction = glm::vec3(0.0f, 0.0f, 1.0f);
	float positionPadding = 0.0f;
};

struct GameObject 
{
	std::string name;
	Model Model;
	Shader& Shader;
	int Id;
};

class GameScene 
{
public:
	GameScene(Framebuffer& defaultFramebuffer);
	~GameScene();

	void Update(float deltaTime);
	void PhysicsUpdate(float timeStep);
	void Render(Renderer& renderer);
	void ImGuiRender();
	void DrawHierarchy(const GameObject& gameobject);
private:
	reactphysics3d::PhysicsCommon m_PhysicsCommon;
	reactphysics3d::PhysicsWorld* m_PhysicsWorld;
	reactphysics3d::PhysicsWorld::WorldSettings m_Settings;

	int m_SelectedGameobject = 0;

	RenderPipeline m_TrianglePipeline;
	RenderPipeline m_SkyboxPipeline;

	Framebuffer& m_DefaultFramebuffer;

	ViewportCamera m_Camera = ViewportCamera(m_DefaultFramebuffer);

	Shader m_TextureShader;
	Shader m_ColorShader;
	Shader m_SkyboxShader;

	Model m_Plane;
	Model m_Box;
	Model m_Light;
	Model m_Ball;
	Model m_SkyboxCube;

	std::vector<GameObject> m_GameObjects;

	GlobalUniform m_GlobalCameraUniform;
	GlobalUniform m_GlobalLightUniform;

	CameraUniformBlock m_CameraUniformBlock = CameraUniformBlock();
	DirectionalLight m_LightBlock = DirectionalLight();
};