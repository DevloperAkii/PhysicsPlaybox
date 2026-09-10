#include "GameScene.h"
#include "core/Application.h"
#include <print>

GameScene::GameScene(Renderer& renderer, Framebuffer& defaultFramebuffer) : m_Renderer(renderer), m_DefaultFramebuffer(defaultFramebuffer),
m_TrianglePipeline
(
	RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::LESS),
	RenderPipeline::BlendData(true, RenderPipeline::BlendFunctionFactor::SRC_ALPHA, RenderPipeline::BlendFunctionFactor::ONE_MINUS_SRC_ALPHA),
	RenderPipeline::CullFaceData(true, RenderPipeline::CullFace::BACK),
	(uint32_t)RenderPipeline::BitField::COLOR_BUFFER_BIT | (uint32_t)RenderPipeline::BitField::DEPTH_BUFFER_BIT,
	RenderPipeline::PolygonType::TRIANGLES
),
m_SkyboxPipeline
(
	RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::LEQUAL),
	RenderPipeline::BlendData(true, RenderPipeline::BlendFunctionFactor::SRC_ALPHA, RenderPipeline::BlendFunctionFactor::ONE_MINUS_SRC_ALPHA),
	RenderPipeline::CullFaceData(false),
	0,
	RenderPipeline::PolygonType::TRIANGLES
)
{
	m_Settings.defaultVelocitySolverNbIterations = 8;
	m_Settings.isSleepingEnabled = true;
	m_Settings.gravity = reactphysics3d::Vector3(0, -9.81, 0);
	m_PhysicsWorld = m_PhysicsCommon.createPhysicsWorld(m_Settings);

	//Shader
	m_TextureShader.Load(RESOURCE_PATH"shaders/TextureShader.glsl");
	m_ColorShader.Load(RESOURCE_PATH"shaders/ColorShader.glsl");
	m_SkyboxShader.Load(RESOURCE_PATH"shaders/SkyboxShader.glsl");

	//Plane
	m_Plane.Load(RESOURCE_PATH"models/Plane.obj");
	m_Plane.Setup();
	m_Plane.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//Box
	m_Box.Load(RESOURCE_PATH"models/Box/Box.obj");
	m_Box.Setup();

	//Ball
	m_Ball.Load(RESOURCE_PATH"models/Ball.obj");
	m_Ball.Setup();
	m_Ball.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//Skybox Cube
	m_SkyboxCube = m_Box;
	m_SkyboxCube.UploadUniform({ UniformType::Vec3, "u_AboveHorizonColor", glm::vec3(0.10f, 0.25f, 0.65f) });
	m_SkyboxCube.UploadUniform({ UniformType::Vec3, "u_HorizonColor", glm::vec3(0.65f, 0.78f, 0.95f) });
	m_SkyboxCube.UploadUniform({ UniformType::Vec3, "u_BelowHorizonColor", glm::vec3(0.15f, 0.16f, 0.18f) });

	//Light
	m_Light.Load(RESOURCE_PATH"models/Sunlight.obj");
	m_Light.Setup();
	m_Light.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	//Dragon
	m_Dragon.Load(RESOURCE_PATH"models/StanfordDragon.obj");
	m_Dragon.Setup();
	m_Dragon.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	m_GlobalCameraUniform.Setup(sizeof(CameraUniformBlock));
	m_GlobalLightUniform.Setup(sizeof(DirectionalLight));

	m_PlaneGameObject.AddComponet<MeshRenderer>(m_Renderer, m_Plane, m_ColorShader);
	m_PlaneGameObject.AddComponet<BoxCollider>(&m_PhysicsCommon);
	m_PlaneGameObject.AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::STATIC);
	m_PlaneGameObject.transform.Scale = glm::vec3(50.0f, 0.1f, 50.0f);
	m_PlaneGameObject.Init();

	m_BoxGameObject.AddComponet<MeshRenderer>(m_Renderer, m_Box, m_TextureShader);
	m_BoxGameObject.AddComponet<ConvexCollider>(&m_PhysicsCommon, m_Box);
	m_BoxGameObject.AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC);
	m_BoxGameObject.transform.Position = glm::vec3(0.5f, 6.0f, 0.0f);
	m_BoxGameObject.Init();

	m_BallGameObject.AddComponet<MeshRenderer>(m_Renderer, m_Ball, m_ColorShader);
	m_BallGameObject.AddComponet<SphereCollider>(&m_PhysicsCommon);
	m_BallGameObject.AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC);
	m_BallGameObject.transform.Position = glm::vec3(0.0f, 10.0f, 0.0f);
	m_BallGameObject.Init();

	m_LightGameObject.AddComponet<MeshRenderer>(m_Renderer, m_Light, m_ColorShader);
	m_LightGameObject.transform.Position = glm::vec3(0.0f, 4.0f, 0.0f);
	m_LightGameObject.transform.Rotation = glm::rotate(m_LightGameObject.transform.Rotation, glm::radians(-45.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	m_LightGameObject.Init();

	m_DragonGameObject.AddComponet<MeshRenderer>(m_Renderer, m_Dragon, m_ColorShader);
	m_DragonGameObject.AddComponet<ConvexCollider>(&m_PhysicsCommon, m_Dragon);
	m_DragonGameObject.AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::STATIC);
	m_DragonGameObject.transform.Position = glm::vec3(0.0f, 1.0f, 0.0f);
	m_DragonGameObject.transform.Scale = glm::vec3(0.02f);
	m_DragonGameObject.Init();
}

GameScene::~GameScene()
{

}

void GameScene::Update(float deltaTime)
{
	m_Camera.Update(deltaTime);
	m_CameraUniformBlock.ViewMatrix = m_Camera.GetViewMatrix();
	m_CameraUniformBlock.ProjectionMatrix = m_Camera.GetProjectionMatrix();

	m_LightBlock.Direction = m_LightGameObject.transform.Rotation * glm::vec3(0.0f, 0.0f, 1.0f);

	if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_SPACE)) m_Play = !m_Play ? true : false;

	//Guizmo Settings
	if (!m_Camera.IsMoving())
	{
		if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_W)) Renderer::m_CurrentOperation = ImGuizmo::TRANSLATE;
		if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_E)) Renderer::m_CurrentOperation = ImGuizmo::ROTATE;
		if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_R)) Renderer::m_CurrentOperation = ImGuizmo::SCALE;

		if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_X))
		{
			switch (Renderer::m_CurrentMode)
			{
			case ImGuizmo::LOCAL:
				Renderer::m_CurrentMode = ImGuizmo::WORLD;
				break;
			case ImGuizmo::WORLD:
				Renderer::m_CurrentMode = ImGuizmo::LOCAL;
				break;
			}
		}
	}
}

void GameScene::PhysicsUpdate(float timeStep)
{
	m_PhysicsWorld->update(timeStep);

	m_PlaneGameObject.PhysicsUpdate();
	m_BoxGameObject.PhysicsUpdate();
	m_BallGameObject.PhysicsUpdate();
	m_LightGameObject.PhysicsUpdate();
	m_DragonGameObject.PhysicsUpdate();
}

void GameScene::Render(Renderer& renderer)
{
	//Global Uniform
	m_GlobalCameraUniform.UploadData(GlobalUniform::GlobalSubBuffer(0, sizeof(CameraUniformBlock), &m_CameraUniformBlock));
	m_GlobalLightUniform.UploadData(GlobalUniform::GlobalSubBuffer(1, sizeof(DirectionalLight), &m_LightBlock));

	renderer.UploadGlobalBuffer(m_GlobalCameraUniform);
	renderer.UploadGlobalBuffer(m_GlobalLightUniform);

	renderer.SetPipeline(m_TrianglePipeline);

	renderer.NewFrame(m_Camera);

	m_PlaneGameObject.Update();
	m_BoxGameObject.Update();
	m_BallGameObject.Update();
	m_LightGameObject.Update();
	m_DragonGameObject.Update();

	renderer.EndFrame();

	renderer.SetPipeline(m_SkyboxPipeline);
	renderer.NewFrame(m_Camera);

	renderer.Sumbit(m_SkyboxCube, m_SkyboxShader);

	renderer.EndFrame();
}

void GameScene::ImGuiRender()
{
	//------------Render ImGuizmo------------
	Renderer::RenderMovementGizmo(m_Camera.GetViewMatrix(), m_Camera.GetProjectionMatrix(), m_BoxGameObject);
	//---------------------------------------

	//------------Render ImGui Inspector------------
	ImGui::Begin("Inspector");
	auto& io = ImGui::GetIO();
	ImGui::Text("FPS %.1f", io.Framerate);
	ImGui::End();
	//----------------------------------------------

}

//void GameScene::DrawHierarchy(const Gameobject& gameobject)
//{
//	ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
//	if (m_SelectedGameobject == gameobject.Id) flags |= ImGuiTreeNodeFlags_Selected;
//
//	ImGui::PushID(gameobject.Id);
//	std::string label = gameobject.name + "##" + std::to_string(gameobject.Id);
//	bool isNodeOpen = ImGui::TreeNodeEx(label.c_str(), flags);
//
//	if (ImGui::IsItemClicked()) m_SelectedGameobject = gameobject.Id;
//	if (isNodeOpen) ImGui::TreePop();
//
//	ImGui::PopID();
//}