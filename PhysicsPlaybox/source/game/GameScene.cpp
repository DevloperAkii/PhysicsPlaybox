#include "GameScene.h"
#include "core/Application.h"
#include <print>

GameScene::GameScene(Framebuffer& defaultFramebuffer) : m_DefaultFramebuffer(defaultFramebuffer),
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
	(uint32_t)RenderPipeline::BitField::COLOR_BUFFER_BIT | (uint32_t)RenderPipeline::BitField::DEPTH_BUFFER_BIT,
	RenderPipeline::PolygonType::TRIANGLES
)
{
	m_Settings.defaultVelocitySolverNbIterations = 8;
	m_Settings.isSleepingEnabled = false;
	m_Settings.gravity = reactphysics3d::Vector3(0, -9.81, 0);
	m_PhysicsWorld = m_PhysicsCommon.createPhysicsWorld(m_Settings);

	//Shader
	m_TextureShader.Load(RESOURCE_PATH"shaders/TextureShader.glsl");
	m_ColorShader.Load(RESOURCE_PATH"shaders/ColorShader.glsl");
	m_SkyboxShader.Load(RESOURCE_PATH"shaders/SkyboxShader.glsl");

	//Plane
	m_Plane.Load(RESOURCE_PATH"models/Plane.obj");
	m_Plane.Setup();

	m_Plane.SetScale(glm::vec3(50.0f, 0.1f, 50.0f));
	m_Plane.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });
	m_Plane.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::STATIC, PhysicsShapeType::BOX);

	//Box
	m_Box.Load(RESOURCE_PATH"models/Box/Box.obj");
	m_Box.Setup();
	m_Box.SetPosition(glm::vec3(0.0f, 1.0f, 0.0f));
	m_Box.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC, PhysicsShapeType::BOX);

	//Ball
	m_Ball.Load(RESOURCE_PATH"models/Ball.obj");
	m_Ball.Setup();

	m_Ball.SetPosition(glm::vec3(1.0f, 4.0f, 0.0f));
	m_Ball.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::DYNAMIC, PhysicsShapeType::SPHERE);

	//Skybox Cube
	m_SkyboxCube = m_Box;
	m_SkyboxCube.UploadUniform({ UniformType::Vec3, "u_AboveHorizonColor", glm::vec3(0.10f, 0.25f, 0.65f) });
	m_SkyboxCube.UploadUniform({ UniformType::Vec3, "u_HorizonColor", glm::vec3(0.65f, 0.78f, 0.95f) });
	m_SkyboxCube.UploadUniform({ UniformType::Vec3, "u_BelowHorizonColor", glm::vec3(0.15f, 0.16f, 0.18f) });

	//Light
	m_Light.Load(RESOURCE_PATH"models/Sunlight.obj");
	m_Light.Setup();

	m_Light.SetPosition({ 0.0f, 4.0f, 0.0f });
	m_Light.Rotate(-45.0f, glm::vec3(1.0f, 0.0f, 0.0f));
	m_Light.InitPhysics(m_PhysicsCommon, m_PhysicsWorld, reactphysics3d::BodyType::STATIC, PhysicsShapeType::BOX);

	m_Light.UploadUniform({ UniformType::Vec3, "u_Color", glm::vec3(1.0f) });

	m_GlobalCameraUniform.Setup(sizeof(CameraUniformBlock));
	m_GlobalLightUniform.Setup(sizeof(DirectionalLight));
}

GameScene::~GameScene()
{

}

void GameScene::Update(float deltaTime)
{
	m_Camera.Update(deltaTime);
	m_CameraUniformBlock.ViewMatrix = m_Camera.GetViewMatrix();
	m_CameraUniformBlock.ProjectionMatrix = m_Camera.GetProjectionMatrix();

	m_LightBlock.Direction = m_Light.GetForward();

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
	for (int i = 0; i < 80; i++) 
	{
		m_Plane.SyncFromPhysics();
		m_Ball.SyncFromPhysics();
		m_Box.SyncFromPhysics();
	}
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

	renderer.Sumbit(m_Plane , m_ColorShader);
	renderer.Sumbit(m_Light , m_ColorShader);
	renderer.Sumbit(m_Ball  , m_ColorShader);
	renderer.Sumbit(m_Box   , m_TextureShader);

	renderer.SetPipeline(m_SkyboxPipeline);
	renderer.Sumbit(m_SkyboxCube, m_SkyboxShader);

	renderer.EndFrame();
}

void GameScene::ImGuiRender()
{
	//------------Render ImGuizmo------------
	Renderer::RenderMovementGizmo(m_Camera.GetViewMatrix(), m_Camera.GetProjectionMatrix(), m_Light);
	//---------------------------------------

	//------------Render ImGui Inspector------------
	ImGui::Begin("Inspector");
	auto& io = ImGui::GetIO();
	ImGui::Text("FPS %.1f", io.Framerate);
	ImGui::End();
	//----------------------------------------------

}