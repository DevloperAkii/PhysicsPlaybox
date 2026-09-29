#pragma once
#include "renderer/Renderer.h"
#include "renderer/Framebuffer.h"
#include "renderer/Model.h"

#include "core/ViewportCamera.h"
#include "core/ResourceManager.h"

#include "game/GameObject.h"
#include "game/components/MeshRenderer.h"
#include "game/components/Rigidbody.h"
#include "game/components/collider/BoxCollider.h"
#include "game/components/collider/SphereCollider.h"
#include "game/components/collider/ConvexCollider.h"
#include "game/components/collider/ConcaveCollider.h"


#include "game/Scene.h"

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


class GameScene 
{
public:
	GameScene(Renderer& renderer, Framebuffer& defaultFramebuffer);
	~GameScene();

	void Update(float deltaTime);
	void PhysicsUpdate(float timeStep);
	void Render(Renderer& renderer);
	void ImGuiRender();
	void DrawHierarchy(const GameObject& gameobject, int index);
private:
	reactphysics3d::PhysicsCommon m_PhysicsCommon;
	reactphysics3d::PhysicsWorld* m_PhysicsWorld;
	reactphysics3d::PhysicsWorld::WorldSettings m_Settings;
	Renderer& m_Renderer;

	int m_SelectedGameobject = 0;
	bool m_Play = false;

	RenderPipeline m_TrianglePipeline;
	RenderPipeline m_SkyboxPipeline;

	Framebuffer& m_DefaultFramebuffer;

	ViewportCamera m_Camera = ViewportCamera(m_DefaultFramebuffer);

	std::shared_ptr<Shader> m_TextureShader;
	std::shared_ptr<Shader> m_ColorShader;
	std::shared_ptr<Shader> m_SkyboxShader;

	std::shared_ptr<Model> m_Plane;
	std::shared_ptr<Model> m_Box;
	std::shared_ptr<Model> m_Light;
	std::shared_ptr<Model> m_Ball;
	std::shared_ptr<Model> m_SkyboxCube;

	Scene m_DefualtScene = Scene(m_Renderer, m_PhysicsWorld, &m_PhysicsCommon);

	GlobalUniform m_GlobalCameraUniform;
	GlobalUniform m_GlobalLightUniform;

	CameraUniformBlock m_CameraUniformBlock = CameraUniformBlock();
	DirectionalLight m_LightBlock = DirectionalLight();
};