#pragma once
#include <vector>
#include <unordered_map>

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
	std::string Type = "";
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

	uint32_t VertexArray;

	Mesh(std::vector<Vertex> vertices, std::vector<uint32_t> indices, uint32_t materialIndex) 
		: Vertices(vertices), Indices(indices), MaterialIndex(materialIndex){}
};

class Model
{
public:
	void Load(std::string const& path, bool flipTextures = true);
	void Setup();

	glm::mat4& GetModelMatrix();

	glm::vec3& GetPosition();
	glm::quat& GetRotation();
	glm::vec3& GetScale();
	glm::vec3 GetForward();

	void SetPosition(glm::vec3 position);
	void SetScale(glm::vec3 scale);
	void SetRotation(glm::quat rotation);
	void Rotate(float angle, glm::vec3 axis);

	void UploadUniform(UniformData uniformData);
	std::vector<UniformData>& GetUniforms();

	MeshMaterial& GetMaterial(uint32_t index);
public:
	std::vector<Mesh> Meshes;
private:
	void ProcessNode(const aiScene* scene, aiNode* node);
	Mesh ProcessMesh(const aiScene* scene, aiMesh* mesh);

	void LoadMaterialTextures(aiMaterial* mat, aiMesh* mesh, aiTextureType type, MeshMaterial& material, std::string typeName);
	std::filesystem::path Find_file_in_directory(const std::filesystem::path& dir_path, const std::string& target_name);
	uint32_t TextureFromFile(std::string const& path);
private:
	std::vector<MeshMaterial> m_Materials;
	std::vector<UniformData> m_UnifromData;

	bool m_FlipTextures = false;

	std::string m_Directory;

	glm::vec3 m_Position = glm::vec3(0.0f);
	glm::quat m_Rotation = glm::identity<glm::quat>();
	glm::vec3 m_Scale	 = glm::vec3(1.0f);

	glm::mat4 m_ModelMatrix = glm::mat4(1.0f);
};
