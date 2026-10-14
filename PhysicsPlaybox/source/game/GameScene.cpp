#include "GameScene.h"
#include "core/Application.h"
#include "components/collider/ColliderDebug.h"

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
),
m_ColliderLinePipeline
(
		RenderPipeline::DepthData(true, RenderPipeline::DepthFunction::LESS),
		RenderPipeline::BlendData(false, RenderPipeline::BlendFunctionFactor::SRC_ALPHA, RenderPipeline::BlendFunctionFactor::ONE_MINUS_SRC_ALPHA),
		RenderPipeline::CullFaceData(false),
		0,
		RenderPipeline::PolygonType::LINES
)
{

	//Shader
	m_SkyboxShader = ResourceManager::LoadShader(RESOURCE_PATH"shaders/SkyboxShader.glsl");
	m_ColliderDebugShader = ResourceManager::LoadShader(RESOURCE_PATH "shaders/ColorShader.glsl");

	//Skybox Cube
	m_SkyboxCube = ResourceManager::LoadModel(RESOURCE_PATH"models/Box/Box.obj");
	m_SkyboxCube->UploadUniform({ UniformType::Vec3, "u_AboveHorizonColor", glm::vec3(0.10f, 0.25f, 0.65f) });
	m_SkyboxCube->UploadUniform({ UniformType::Vec3, "u_HorizonColor", glm::vec3(0.65f, 0.78f, 0.95f) });
	m_SkyboxCube->UploadUniform({ UniformType::Vec3, "u_BelowHorizonColor", glm::vec3(0.15f, 0.16f, 0.18f) });

	m_GlobalCameraUniform.Setup(sizeof(CameraUniformBlock));
	m_GlobalLightUniform.Setup(sizeof(DirectionalLight));

	m_GameScene.renderer = &renderer;
	m_TestScene.renderer = &renderer;

	m_GameScene.Load(RESOURCE_PATH"scenes/GameScene.scene");
	m_TestScene.Load(RESOURCE_PATH"scenes/TestScene.scene");

	m_GameScene.Init();
	m_TestScene.Init();
}

GameScene::~GameScene()
{

}

void GameScene::Update(float deltaTime)
{
	if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_1)) {
		m_GameScene.Load(RESOURCE_PATH"scenes/GameScene.scene");
		m_GameScene.Init();
		m_CurrentScene = &m_GameScene;
	}
	if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_2)) {
		m_TestScene.Load(RESOURCE_PATH"scenes/TestScene.scene");
		m_TestScene.Init();
		m_CurrentScene = &m_TestScene;
	}

	m_CurrentScene->Update();

	if (!m_Play) m_ViewportCamera.Update(deltaTime);

	m_CameraUniformBlock.ViewMatrix = m_ViewportCamera.GetViewMatrix();
	m_CameraUniformBlock.ProjectionMatrix = m_ViewportCamera.GetProjectionMatrix();

	std::shared_ptr<GameObject> lightGameObject = m_CurrentScene->GetGameObjectByName("Light");
	if(lightGameObject) m_LightBlock.Direction = lightGameObject->transform.GetForwardVector();

	if (m_Play) 
	{
		Input::CaptureCursor(Input::IsKeyHold(Keycode::KEY_ESCAPE) ? false : true);
		auto cameraGameObject = m_CurrentScene->GetGameObjectByName("PlayerCamera");
		auto playerCamera = cameraGameObject->GetComponent<PlayerCamera>();
		m_CameraUniformBlock.ViewMatrix = playerCamera->GetViewMatrix();
	}

	if (Input::IsKeyHold(Keycode::KEY_LEFT_CONTROL)) {
		if(!m_Play && Input::IsKeyPressedCurrentFrame(Keycode::KEY_S)) m_CurrentScene->Save(RESOURCE_PATH"scenes/GameScene.scene");
		if (Input::IsKeyPressedCurrentFrame(Keycode::KEY_D)) 
		{
			if(auto gameobject = m_CurrentScene->GetAllGameObjects()[m_SelectedGameobject]){
				auto duplicateGameObject = m_CurrentScene->DuplicateGameObject(*gameobject);
				duplicateGameObject->Init();
				m_SelectedGameobject = m_CurrentScene->GetAllGameObjects().size() - 1;
			}
		}
	}

	//Guizmo Settings
	if (!m_ViewportCamera.IsMoving())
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
	if(m_Play)
		m_CurrentScene->PhysicsUpdate(timeStep);
}

void GameScene::Render(Renderer& renderer)
{
	// 1. Upload global uniforms
	m_GlobalCameraUniform.UploadData(GlobalUniform::GlobalSubBuffer(0, sizeof(CameraUniformBlock), &m_CameraUniformBlock));
	m_GlobalLightUniform.UploadData(GlobalUniform::GlobalSubBuffer(1, sizeof(DirectionalLight), &m_LightBlock));

	renderer.UploadGlobalBuffer(m_GlobalCameraUniform);
	renderer.UploadGlobalBuffer(m_GlobalLightUniform);

	// 2. Main Render Phase (Opaque / Game Scene Objects)
	renderer.SetPipeline(m_TrianglePipeline);
	renderer.NewFrame(m_ViewportCamera);

	m_CurrentScene->Render();

	renderer.EndFrame(); // Processes and renders the opaque object queue

	if (m_ShowColliders && m_ColliderDebugShader)
	{
		renderer.SetPipeline(m_ColliderLinePipeline);
		renderer.NewFrame(m_ViewportCamera);

		auto vertices = BuildColliderDebugGeometry(
			m_CurrentScene->GetAllGameObjects());

		renderer.SubmitDebugLines(
			vertices,
			*m_ColliderDebugShader,
			glm::vec3(0.1f, 1.0f, 0.2f));

		renderer.EndFrame();
	}

	// 3. Environment & Overlays Phase
	renderer.SetPipeline(m_SkyboxPipeline);
	renderer.NewFrame(m_ViewportCamera); // Binds framebuffer, clears bits specified by pipeline

	// Submit Skybox to the queue
	renderer.Sumbit(*m_SkyboxCube, *m_SkyboxShader);

	// Flush the queue (renders the skybox)
	renderer.EndFrame();
}


void GameScene::ImGuiRender()
{
	std::vector<std::shared_ptr<GameObject>>& gameobjects = m_CurrentScene->GetAllGameObjects();
	//------------Render ImGuizmo------------
	if (!m_Play && m_SelectedGameobject >= 0 && m_SelectedGameobject < gameobjects.size())
		Renderer::RenderMovementGizmo(m_ViewportCamera.GetViewMatrix(), m_ViewportCamera.GetProjectionMatrix(), *gameobjects[m_SelectedGameobject]);
	//---------------------------------------

	//------------Render ImGui Inspector------------
	ImGui::Begin("Inspector");
	auto& io = ImGui::GetIO();
	ImGui::Text("FPS %.1f", io.Framerate);

	if (ImGui::Button(!m_Play ? "Play" : "Stop")) m_Play = !m_Play ? true : false;
	ImGui::Checkbox("Show Colliders", &m_ShowColliders);

	ImGui::Text("Game Object Count %.0f", (float)gameobjects.size());

	if (ImGui::BeginPopupContextWindow())
	{	
		if (ImGui::Button("Create a Concave Plane")) 
		{
			std::shared_ptr<GameObject> planeGameObject = m_CurrentScene->CreateGameObject("Plane");

			auto meshRenderer = planeGameObject->AddComponent<MeshRenderer>();

			meshRenderer->SetModel(RESOURCE_PATH"models/Plane.obj");
			meshRenderer->SetShader(RESOURCE_PATH"shaders/ColorShader.glsl");

			planeGameObject->AddComponent<ConcaveCollider>()->SetModel(meshRenderer->GetModel().get());
			planeGameObject->AddComponent<Rigidbody>()->SetBodyType(reactphysics3d::BodyType::STATIC);
			
			planeGameObject->transform.Scale = glm::vec3(1.0f, 0.1f, 1.0f);

			planeGameObject->Init();

			auto model = meshRenderer->GetModel();
			model->UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(0.8f) });
			
			m_SelectedGameobject = gameobjects.size() - 1;
		}
		if (ImGui::Button("Create a Dynamic Box")) 
		{
			std::shared_ptr<GameObject> boxGameObject = m_CurrentScene->CreateGameObject("Box");

			auto meshRenderer = boxGameObject->AddComponent<MeshRenderer>();

			meshRenderer->SetModel(RESOURCE_PATH"models/Box/Box.obj");
			meshRenderer->SetShader(RESOURCE_PATH"shaders/TextureShader.glsl");

			boxGameObject->AddComponent<BoxCollider>();
			boxGameObject->AddComponent<Rigidbody>()->SetBodyType(reactphysics3d::BodyType::DYNAMIC);
			boxGameObject->transform.Position = glm::vec3(0.0f, 1.0f, 0.0f);

			boxGameObject->Init();
			m_SelectedGameobject = gameobjects.size() - 1;
		}
		if (ImGui::Button("Create a Static Box")) 
		{
			std::shared_ptr<GameObject> boxGameObject = m_CurrentScene->CreateGameObject("Box");

			auto meshRenderer = boxGameObject->AddComponent<MeshRenderer>();

			meshRenderer->SetModel(RESOURCE_PATH"models/Box/Box.obj");
			meshRenderer->SetShader(RESOURCE_PATH"shaders/TextureShader.glsl");

			boxGameObject->AddComponent<BoxCollider>();
			boxGameObject->AddComponent<Rigidbody>()->SetBodyType(reactphysics3d::BodyType::STATIC);
			boxGameObject->transform.Position = glm::vec3(0.0f, 1.0f, 0.0f);

			boxGameObject->Init();
			m_SelectedGameobject = gameobjects.size() - 1;
		}
		if (ImGui::Button("Create a Ball")) 
		{
			std::shared_ptr<GameObject> sphereGameObject = m_CurrentScene->CreateGameObject("Ball");

			auto meshRenderer = sphereGameObject->AddComponent<MeshRenderer>();

			meshRenderer->SetModel(RESOURCE_PATH"models/Ball.obj");
			meshRenderer->SetShader(RESOURCE_PATH"shaders/ColorShader.glsl");

			sphereGameObject->AddComponent<SphereCollider>();
			sphereGameObject->AddComponent<Rigidbody>()->SetBodyType(reactphysics3d::BodyType::DYNAMIC);

			sphereGameObject->transform.Position = glm::vec3(0.0f, 1.0f, 0.0f);

			sphereGameObject->Init();

			auto model = meshRenderer->GetModel();
			model->UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(0.8f) });

			m_SelectedGameobject = gameobjects.size() - 1;
		}
		if(ImGui::Button("Remove Selected"))
		{
			m_CurrentScene->DeleteGameObject(m_SelectedGameobject);
			m_SelectedGameobject = m_SelectedGameobject > 0 ? m_SelectedGameobject - 1 :  0;
		}
		ImGui::EndPopup();
	}
	for (int i = 0; i < gameobjects.size(); i++) 
	{
		auto& gameobject = gameobjects[i];
		DrawHierarchy(*gameobject, i);
	}
	ImGui::End();

	ImGui::Begin("Properties");
	auto gameobject = gameobjects[m_SelectedGameobject];
	if (gameobject) 
	{
		auto rigidbody = gameobject->GetComponent<Rigidbody>();
		if (ImGui::DragFloat3("Position", &gameobject->transform.Position[0], 0.1f)) 
		{
			if (rigidbody) 
			{
				rigidbody->SetPosition(gameobject->transform.Position);
				rigidbody->SetRotation(gameobject->transform.Rotation);
			}
		}

		glm::vec3 eulerAngles = glm::degrees(glm::eulerAngles(gameobject->transform.Rotation));
		if (ImGui::DragFloat3("Euler", &eulerAngles[0], 0.1f)) 
		{
			gameobject->transform.Rotation = glm::quat(glm::radians(eulerAngles));
			if (rigidbody)
			{
				rigidbody->SetPosition(gameobject->transform.Position);
				rigidbody->SetRotation(gameobject->transform.Rotation);
			}
		}

		ImGui::DragFloat3("Scale", &gameobject->transform.Scale[0], 0.1f);
		ImGui::Separator();
		auto components = gameobject->GetComponents();

		ImGui::Text("Component Count: %.0f", (float)components.size());
		for (auto comp : components) 
		{
			comp->ImGuiRender();
		}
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