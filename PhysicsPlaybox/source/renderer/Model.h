#pragma once
#include <vector>
#include <unordered_map>
#include <set>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <ImGui.h>
#include <ImGuizmo.h>

#include <filesystem>

#include "core/ViewportCamera.h"
#include "Shader.h"

struct MeshTexture 
{
	std::string TexturePath = "";
	std::string TypeName = "";
	uint32_t TextureID = 0;
};

struct MeshMaterial 
{
	std::vector<MeshTexture> Textures;
	int MaterialIndex = -1;
	bool IsTransparent = false;
};

struct Vertex
{
	glm::vec3 Position;
	glm::vec3 Normal;
	glm::vec2 TexCoords;
	glm::vec3 Tangent;
};

struct Mesh
{
	std::vector<Vertex> Vertices;
	std::vector<uint32_t> Indices;
	uint32_t MaterialIndex = -1;

	uint32_t VertexArray = 0;

	Mesh(std::vector<Vertex> vertices, std::vector<uint32_t> indices, uint32_t materialIndex) 
		: Vertices(vertices), Indices(indices), MaterialIndex(materialIndex){}
};

enum class PhysicsShapeType 
{
	BOX,
	SPHERE,
	CAPSULE,
};

// Add to Model class if Meshes is private, or define as a helper:
struct FlatModelData {
	std::vector<glm::vec3> Positions;
	std::vector<uint32_t> Indices;
};

class Model
{
public:
	void Load(std::string const& path, bool flipTextures = true);
	void Setup();

	void UploadUniform(UniformData uniformData);
	void ClearUniforms();

	std::vector<UniformData>& GetUniforms();

	MeshMaterial& GetMaterial(uint32_t index);
	std::vector<Vertex> GetVertices() const;
public:
	std::vector<Mesh> Meshes;
private:
	void ProcessNode(const aiScene* scene, aiNode* node);
	Mesh ProcessMesh(const aiScene* scene, aiMesh* mesh);

	void LoadMaterialTextures(aiMaterial* mat, aiMesh* mesh, aiTextureType type, MeshMaterial& material, std::string typeName);
	std::filesystem::path Find_file_in_directory(const std::filesystem::path& dir_path, const std::string& target_name);
	uint32_t TextureFromFile(std::string const& path);
private:
	friend class ResourceManager;
	friend class MeshRenderer;
	friend class ConcaveCollider;
	friend class ConvexCollider;

	std::vector<MeshMaterial> m_Materials;
	std::vector<UniformData> m_UnifromData;
	std::vector<Mesh> m_RealMeshs;

	bool m_FlipTextures = false;

	std::string m_Directory;

	std::string m_Path;
};
