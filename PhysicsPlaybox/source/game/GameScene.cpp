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

	m_DefualtScene.renderer		 = &m_Renderer;
	m_DefualtScene.physicsWorld  = m_PhysicsWorld;
	m_DefualtScene.physicsCommon = &m_PhysicsCommon;

	//Shader
	m_SkyboxShader = ResourceManager::LoadShader(RESOURCE_PATH"shaders/SkyboxShader.glsl");

	//Skybox Cube
	m_SkyboxCube = ResourceManager::LoadModel(RESOURCE_PATH"models/Box/Box.obj");
	m_SkyboxCube->UploadUniform({ UniformType::Vec3, "u_AboveHorizonColor", glm::vec3(0.10f, 0.25f, 0.65f) });
	m_SkyboxCube->UploadUniform({ UniformType::Vec3, "u_HorizonColor", glm::vec3(0.65f, 0.78f, 0.95f) });
	m_SkyboxCube->UploadUniform({ UniformType::Vec3, "u_BelowHorizonColor", glm::vec3(0.15f, 0.16f, 0.18f) });

	m_GlobalCameraUniform.Setup(sizeof(CameraUniformBlock));
	m_GlobalLightUniform.Setup(sizeof(DirectionalLight));

	m_DefualtScene.Load(RESOURCE_PATH"scenes/TestScene.scene");
	m_DefualtScene.Init();
}

GameScene::~GameScene()
{

}

void GameScene::Update(float deltaTime)
{
	m_Camera.Update(deltaTime);
	m_CameraUniformBlock.ViewMatrix = m_Camera.GetViewMatrix();
	m_CameraUniformBlock.ProjectionMatrix = m_Camera.GetProjectionMatrix();

	std::shared_ptr<GameObject> lightGameObject = m_DefualtScene.GetGameObjectByName("Light");
	m_LightBlock.Direction = lightGameObject->transform.Rotation * glm::vec3(0.0f, 0.0f, 1.0f);

	if(Input::IsKeyPressedCurrentFrame(Keycode::KEY_P)) m_BeginPhysics = !m_BeginPhysics ? true : false;

	if (Input::IsKeyHold(Keycode::KEY_LEFT_CONTROL) && Input::IsKeyPressedCurrentFrame(Keycode::KEY_S)) m_DefualtScene.Save(RESOURCE_PATH"scenes/TestScene.scene");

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
	if(m_BeginPhysics)
		m_PhysicsWorld->update(timeStep);
		m_DefualtScene.PhysicsUpdate();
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

	m_DefualtScene.Update();

	renderer.EndFrame();

	renderer.SetPipeline(m_SkyboxPipeline);
	renderer.NewFrame(m_Camera);

	renderer.Sumbit(*m_SkyboxCube, *m_SkyboxShader);

	renderer.EndFrame();
}

void GameScene::ImGuiRender()
{
	std::vector<std::shared_ptr<GameObject>>& gameobjects = m_DefualtScene.GetAllGameObjects();
	//------------Render ImGuizmo------------
	Renderer::RenderMovementGizmo(m_Camera.GetViewMatrix(), m_Camera.GetProjectionMatrix(), *gameobjects[m_SelectedGameobject]);
	//---------------------------------------

	//------------Render ImGui Inspector------------
	ImGui::Begin("Inspector");
	auto& io = ImGui::GetIO();
	ImGui::Text("FPS %.1f", io.Framerate);
	ImGui::Text("Game Object Count %.0f", (float)gameobjects.size());

	if (ImGui::BeginPopupContextWindow())
	{
		if (ImGui::Button("Create a Plane")) 
		{
			std::shared_ptr<GameObject> planeGameObject = m_DefualtScene.CreateGameObject("Plane");

			planeGameObject->AddComponet<MeshRenderer>(m_Renderer, RESOURCE_PATH"models/Plane.obj", RESOURCE_PATH"shaders/ColorShader.glsl");
			planeGameObject->AddComponet<BoxCollider>(&m_PhysicsCommon);
			planeGameObject->AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::STATIC);
			
			planeGameObject->Init();
			m_SelectedGameobject = gameobjects.size() - 1;
		}
		if (ImGui::Button("Create a Box")) 
		{
			std::shared_ptr<GameObject> boxGameObject = m_DefualtScene.CreateGameObject("Box");

			boxGameObject->AddComponet<MeshRenderer>(m_Renderer, RESOURCE_PATH"models/Box/Box.obj", RESOURCE_PATH"shaders/TextureShader.glsl");
			boxGameObject->AddComponet<BoxCollider>(&m_PhysicsCommon);
			boxGameObject->AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC);
			boxGameObject->transform.Position = glm::vec3(0.0f, 1.0f, 0.0f);

			boxGameObject->Init();
			m_SelectedGameobject = gameobjects.size() - 1;
		}
		if (ImGui::Button("Create a Ball")) 
		{
			std::shared_ptr<GameObject> sphereGameObject = m_DefualtScene.CreateGameObject("Ball");

			sphereGameObject->AddComponet<MeshRenderer>(m_Renderer, RESOURCE_PATH"models/Ball.obj", RESOURCE_PATH"shaders/ColorShader.glsl");
			sphereGameObject->AddComponet<BoxCollider>(&m_PhysicsCommon);
			sphereGameObject->AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC);
			sphereGameObject->transform.Position = glm::vec3(0.0f, 1.0f, 0.0f);

			sphereGameObject->Init();
			m_SelectedGameobject = gameobjects.size() - 1;
		}
		ImGui::EndPopup();
	}
	for (int i = 0; i < gameobjects.size(); i++) 
	{
		auto& gameobject = gameobjects[i];
		DrawHierarchy(*gameobject, i);
	}
	ImGui::End();
	//----------------------------------------------

}

void GameScene::DrawHierarchy(const GameObject& gameobject, int index)
{
	ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
	if (m_SelectedGameobject == index) flags |= ImGuiTreeNodeFlags_Selected;

	ImGui::PushID(index);
	std::string label = gameobject.name + "##" + std::to_string(index);
	bool isNodeOpen = ImGui::TreeNodeEx(label.c_str(), flags);

	if (ImGui::IsItemClicked()) m_SelectedGameobject = index;
	if (isNodeOpen) ImGui::TreePop();

	ImGui::PopID();
}