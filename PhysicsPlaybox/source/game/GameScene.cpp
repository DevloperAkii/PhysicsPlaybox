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

	m_GlobalCameraUniform.Setup(sizeof(CameraUniformBlock));
	m_GlobalLightUniform.Setup(sizeof(DirectionalLight));


	//Defualt Scene
	std::shared_ptr<GameObject> planeGameObject = m_DefualtScene.CreateGameObject("Plane");

	planeGameObject->AddComponet<MeshRenderer>(m_Renderer, m_Plane, m_ColorShader);
	planeGameObject->AddComponet<BoxCollider>(&m_PhysicsCommon);
	planeGameObject->AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::KINEMATIC);
	planeGameObject->transform.Scale = glm::vec3(30.0f, 0.1f, 30.0f);

	std::shared_ptr<GameObject> boxGameObject = m_DefualtScene.CreateGameObject("Box");

	boxGameObject->AddComponet<MeshRenderer>(m_Renderer, m_Box, m_TextureShader);
	boxGameObject->AddComponet<BoxCollider>(&m_PhysicsCommon);
	boxGameObject->AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC);
	boxGameObject->transform.Position = glm::vec3(0.0f, 6.0f, 0.0f);

	std::shared_ptr<GameObject> ballGameObject = m_DefualtScene.CreateGameObject("Ball");

	ballGameObject->AddComponet<MeshRenderer>(m_Renderer, m_Ball, m_ColorShader);
	ballGameObject->AddComponet<SphereCollider>(&m_PhysicsCommon);
	ballGameObject->AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC);
	ballGameObject->transform.Position = glm::vec3(0.0f, 10.0f, 0.0f);

	std::shared_ptr<GameObject> lightGameObject = m_DefualtScene.CreateGameObject("Light");

	lightGameObject->AddComponet<MeshRenderer>(m_Renderer, m_Light, m_ColorShader);
	lightGameObject->transform.Position = glm::vec3(0.0f, 4.0f, 0.0f);
	lightGameObject->transform.Rotation = glm::rotate(lightGameObject->transform.Rotation, glm::radians(-45.0f), glm::vec3(1.0f, 0.0f, 0.0f));

	m_DefualtScene.Init();

	//Second Scene
	std::shared_ptr<GameObject> planeGameObject_2 = m_Scene_2.CreateGameObject("Plane");

	planeGameObject_2->AddComponet<MeshRenderer>(m_Renderer, m_Plane, m_ColorShader);
	planeGameObject_2->AddComponet<BoxCollider>(&m_PhysicsCommon);
	planeGameObject_2->AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::KINEMATIC);
	planeGameObject_2->transform.Scale = glm::vec3(30.0f, 0.1f, 30.0f);

	std::shared_ptr<GameObject> boxGameObject_2 = m_Scene_2.CreateGameObject("Box");

	boxGameObject_2->AddComponet<MeshRenderer>(m_Renderer, m_Box, m_TextureShader);
	boxGameObject_2->AddComponet<BoxCollider>(&m_PhysicsCommon);
	boxGameObject_2->AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC);
	boxGameObject_2->transform.Position = glm::vec3(0.0f, 6.0f, 0.0f);

	std::shared_ptr<GameObject> ballGameObject_2 = m_Scene_2.CreateGameObject("Ball");

	ballGameObject_2->AddComponet<MeshRenderer>(m_Renderer, m_Ball, m_ColorShader);
	ballGameObject_2->AddComponet<SphereCollider>(&m_PhysicsCommon);
	ballGameObject_2->AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC);
	ballGameObject_2->transform.Position = glm::vec3(0.0f, 10.0f, 0.0f);

	std::shared_ptr<GameObject> lightGameObject_2 = m_Scene_2.CreateGameObject("Light");

	lightGameObject_2->AddComponet<MeshRenderer>(m_Renderer, m_Light, m_ColorShader);
	lightGameObject_2->transform.Position = glm::vec3(0.0f, 4.0f, 0.0f);
	lightGameObject_2->transform.Rotation = glm::rotate(lightGameObject_2->transform.Rotation, glm::radians(-45.0f), glm::vec3(1.0f, 0.0f, 0.0f));

	m_Scene_2.Init();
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

	if (Input::IsKeyHold(Keycode::KEY_2))
		m_Scene_2.PhysicsUpdate();
	else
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

	if (Input::IsKeyHold(Keycode::KEY_2))
		m_Scene_2.Update();
	else
		m_DefualtScene.Update();

	renderer.EndFrame();

	renderer.SetPipeline(m_SkyboxPipeline);
	renderer.NewFrame(m_Camera);

	renderer.Sumbit(m_SkyboxCube, m_SkyboxShader);

	renderer.EndFrame();
}

void GameScene::ImGuiRender()
{
	Scene& scene = Input::IsKeyHold(Keycode::KEY_2) ? m_Scene_2 : m_DefualtScene;
	std::vector<std::shared_ptr<GameObject>>& gameobjects = scene.GetAllGameObjects();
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
		if (ImGui::Button("Create a Box")) 
		{
			std::shared_ptr<GameObject> boxGameObject = scene.CreateGameObject("Box");

			boxGameObject->AddComponet<MeshRenderer>(m_Renderer, m_Box, m_TextureShader);
			boxGameObject->AddComponet<BoxCollider>(&m_PhysicsCommon);
			boxGameObject->AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC);
			boxGameObject->transform.Position = glm::vec3(0.0f, 1.0f, 0.0f);

			boxGameObject->Init();
		}
		if (ImGui::Button("Create a Ball")) 
		{
			std::shared_ptr<GameObject> sphereGameObject = scene.CreateGameObject("Ball");

			sphereGameObject->AddComponet<MeshRenderer>(m_Renderer, m_Ball, m_ColorShader);
			sphereGameObject->AddComponet<BoxCollider>(&m_PhysicsCommon);
			sphereGameObject->AddComponet<Rigidbody>(m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC);
			sphereGameObject->transform.Position = glm::vec3(0.0f, 1.0f, 0.0f);

			sphereGameObject->Init();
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