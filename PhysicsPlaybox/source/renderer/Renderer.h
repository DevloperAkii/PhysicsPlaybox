#pragma once
#include <vector>

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "Camera.h"
#include "Framebuffer.h"
#include "Model.h"
#include "Grid.h"

#include "game/GameObject.h"
#include "game/components/Rigidbody.h"

uint32_t glCheckError_(const char* file, int line);

struct Texture 
{
	std::string Name = "";
	uint32_t ID = 0;
};

struct RenderCommand 
{
	uint32_t VertexArray = 0;
	uint32_t VertexCount = 0;
	uint32_t IndiceCount = 0;

	Shader* Shader		 = nullptr;
	std::vector<Texture>	 Textures;
	std::vector<UniformData> Uniforms;

	bool Lit = true;
};

struct RenderPipeline 
{
	enum class PolygonType 
	{
		TRIANGLES		= 0x0004,
		TRIANGLES_FAN	= 0x0006,
		TRIANGLE_STRIP	= 0x0005,
		LINES			= 0x0001,
		LINES_LOOP		= 0x0002,
		POINTS			= 0x0000,
	};

	enum class DepthFunction 
	{
		LESS   = 0x0201,
		EQUAL  = 0x0202,
		LEQUAL = 0x0203,
	};

	enum class BlendFunctionFactor
	{
		SRC_COLOR			= 0x0300,
		ONE_MINUS_SRC_COLOR = 0x0301,
		SRC_ALPHA			= 0x0302,
		ONE_MINUS_SRC_ALPHA = 0x0303,
		DST_ALPHA			= 0x0304,
		ONE_MINUS_DST_ALPHA = 0x0305,
		DST_COLOR			= 0x0306,
		ONE_MINUS_DST_COLOR = 0x0307,
		SRC_ALPHA_SATURATE  = 0x0308,
	};

	enum class BitField 
	{
		DEPTH_BUFFER_BIT    = 0x00000100,
		STENCIL_BUFFER_BIT  = 0x00000400,
		COLOR_BUFFER_BIT	= 0x00004000,
	};

	enum class CullFace
	{
		FRONT = 0x0404,
		BACK = 0x0405,
	};

	struct DepthData 
	{
		bool EnableDepth = true;
		DepthFunction Function = DepthFunction::LESS;
	};

	struct BlendData 
	{
		bool EnableBlending = true;

		BlendFunctionFactor SFactor = BlendFunctionFactor::SRC_ALPHA;
		BlendFunctionFactor FFactor = BlendFunctionFactor::ONE_MINUS_SRC_ALPHA;
	};

	struct CullFaceData 
	{
		bool EnableCullFace = false;
		CullFace Face = CullFace::BACK;
	};

	uint32_t Bit;
	PolygonType Polygon;

	DepthData Depth;
	BlendData Blend;
	CullFaceData CullFace;

	RenderPipeline(DepthData depth, BlendData blend, CullFaceData cullFace = CullFaceData(),
		uint32_t bit = (uint32_t)BitField::COLOR_BUFFER_BIT | (uint32_t)BitField::DEPTH_BUFFER_BIT, PolygonType polygon = PolygonType::TRIANGLES
		) : Bit(bit), Polygon(polygon), Depth(depth), Blend(blend), CullFace(cullFace) { }
};

struct GlobalUniform
{
	struct GlobalSubBuffer 
	{
		uint32_t Index = 0;
		size_t Size = 0;
		void* Data = nullptr;

		GlobalSubBuffer(uint32_t index = 0, size_t size = 0, void* data = nullptr): Index(index), Size(size), Data(data) {}
	};
public:
	void Setup(intptr_t bufferSize);
	void UploadData(GlobalSubBuffer buffer);
private:
	friend class Renderer;

	std::vector<GlobalSubBuffer> BufferData;
	uint32_t Buffer = 0;
};


class Renderer 
{
public:
	Renderer();
	~Renderer();

	void SetPipeline(RenderPipeline& pipeline);
	void UploadGlobalBuffer(GlobalUniform& globalUniform);
	void SetShadowDepthTexture(uint32_t shadowTexture);
	void NewFrame(Camera& camera);
	void Sumbit(Model& model, Shader& shader);
	void Sumbit(Grid& grid, Shader& shader);
	void Sumbit(RenderCommand& command);
	void SubmitDebugLines(const std::vector<glm::vec3>& vertices, Shader& shader, const glm::vec3& color);
	void EndFrame();

	static bool RenderMovementGizmo(glm::mat4& viewMatrix, glm::mat4& projectionMatrix, GameObject& gameObject);
public:
	inline static ImGuizmo::OPERATION m_CurrentOperation = ImGuizmo::TRANSLATE;
	inline static ImGuizmo::MODE m_CurrentMode = ImGuizmo::LOCAL;
private:
	void DrawCommand(RenderCommand cmd);
private:
	std::vector<RenderCommand> m_OpaqueObjectRenderCommands;
	std::vector<RenderCommand> m_TransparentObjectRenderCommands;
	std::vector<GlobalUniform> m_GlobalUnifroms;

	uint32_t m_ShdadowMap = 0;
	uint32_t m_DebugLineVAO = 0;
	uint32_t m_DebugLineVBO = 0;

	RenderPipeline* m_CurrentPipeline = nullptr;
};