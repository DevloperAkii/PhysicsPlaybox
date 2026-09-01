#include "Model.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <stb/stb_image.h>
#include <print>

void Model::Load(std::string const& path, bool flipTextures)
{
	m_FlipTextures = flipTextures;
	std::println("[RESOURCE] : Loading Model At Path {}", path);
	Assimp::Importer importer;
	const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_TransformUVCoords
		| aiProcess_ImproveCacheLocality | aiProcess_CalcTangentSpace);

	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
	{
		std::println("ERROR::ASSIMP::{}", importer.GetErrorString());
		return;
	}

	m_Directory = path.substr(0, path.find_last_of('/'));

	ProcessNode(scene, scene->mRootNode);

	std::vector<Mesh> orignalMeshs = Meshes;
	Meshes.clear();
	for (auto& orignalMesh : orignalMeshs)
	{
		bool combined = false;
		for (auto& mesh : Meshes)
		{
			if (orignalMesh.MaterialIndex == mesh.MaterialIndex)
			{
				uint32_t indicesOffset = (uint32_t)mesh.Vertices.size();
				for (auto& vertex : orignalMesh.Vertices)
				{
					mesh.Vertices.push_back(vertex);
				}
				for (auto& indice : orignalMesh.Indices)
				{
					mesh.Indices.push_back(indice + indicesOffset);
				}
				combined = true;
				break;
			}
		}
		if (!combined)
		{
			Mesh newMesh(orignalMesh.Vertices, orignalMesh.Indices, orignalMesh.MaterialIndex);
			Meshes.push_back(newMesh);
		}
	}

	std::println("[RESOURCE] : Loaded Model At Path {}", path);
}

void Model::Setup() 
{
	for (auto& mesh : Meshes) 
	{
		glGenVertexArrays(1, &mesh.VertexArray);
		glBindVertexArray(mesh.VertexArray);

		uint32_t sphereVertexObject = 0;

		glGenBuffers(1, &sphereVertexObject);
		glBindBuffer(GL_ARRAY_BUFFER, sphereVertexObject);

		glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * mesh.Vertices.size(), mesh.Vertices.data(), GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void*)0);
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void*)(offsetof(Vertex, Normal)));
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void*)(offsetof(Vertex, TexCoords)));
		glEnableVertexAttribArray(3);
		glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void*)(offsetof(Vertex, Tangent)));

		uint32_t sphereIndicesObject = 0;
		glGenBuffers(1, &sphereIndicesObject);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, sphereIndicesObject);

		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(uint32_t) * mesh.Indices.size(), mesh.Indices.data(), GL_STATIC_DRAW);

		glBindVertexArray(0);
	}
	for (auto& mat : m_Materials) 
	{
		//if (mat.MaterialIndex == 0 && mat.Textures.size() == 0) 
		//{
		//	MeshTexture errorTexture;

		//	unsigned char errorTextureData[] = 
		//	{
		//		255, 0, 255,	255, 0, 255,
		//		255, 0, 255,	255, 0, 255  
		//	};

		//	glGenTextures(1, &errorTexture.TextureID);
		//	glBindTexture(GL_TEXTURE_2D, errorTexture.TextureID);

		//	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		//	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, errorTextureData);

		//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

		//	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

		//	mat.Textures.push_back(errorTexture);
		//	break;
		//}
		for (auto& tex : mat.Textures) 
		{
			tex.TextureID = TextureFromFile(tex.TexturePath);
		}
	}
}

glm::mat4& Model::GetModelMatrix()
{
	glm::mat4 translateMat = glm::translate(glm::mat4(1.0f), m_Position);
	glm::mat4 rotateMat = glm::mat4_cast(m_Rotation);
	glm::mat4 scaleMat = glm::scale(glm::mat4(1.0f), m_Scale);

	// Reconstruct compound transform: Translate * Rotate * Scale
	m_ModelMatrix = translateMat * rotateMat * scaleMat;

	return m_ModelMatrix;
}


void Model::SetPosition(glm::vec3 position)
{
	m_Position = position;
}


void Model::SetScale(glm::vec3 scale)
{
	m_Scale = scale;
}

void Model::SetRotation(glm::quat rotation)
{
	m_Rotation = rotation;
}

void Model::Rotate(float angle, glm::vec3 axis)
{
	m_Rotation = glm::rotate(m_Rotation, glm::radians(angle), axis);
}

glm::vec3& Model::GetPosition()
{
	return m_Position;
}

glm::quat& Model::GetRotation()
{
	return m_Rotation;
}

glm::vec3& Model::GetScale()
{
	return m_Scale;
}

glm::vec3 Model::GetForward()
{
	glm::vec3 forward = glm::vec3(m_ModelMatrix[2]);
	return forward;
}

void Model::UploadUniform(UniformData uniformData)
{
	UniformData* existedData = nullptr;
	for (auto& uniform : m_UnifromData)
	{
		if (uniformData.name == uniform.name) existedData = &uniform;
	}
	if (!existedData) 
	{
		m_UnifromData.push_back(uniformData);
	}
	else 
	{
		existedData->value = uniformData.value;
	}
}

std::vector<UniformData>& Model::GetUniforms()
{
	return m_UnifromData;
}

MeshMaterial& Model::GetMaterial(uint32_t index)
{
	MeshMaterial* mat = nullptr;
	for (auto& material : m_Materials) {
		if (material.MaterialIndex == index) mat = &material;
	}
	return *mat;
}

void Model::ProcessNode(const aiScene* scene, aiNode* node)
{
	std::string text = "[RESOURCE] : - Processing Node " + std::string(node->mName.C_Str());
	std::string devider = "";
	for (int i = 0; i < text.length(); i++) 
	{
		devider += "-";
	}
	std::println("{}", devider);
	std::println("{}", text);

	//Processing all mesh of the node
	for (int meshIndex = 0; meshIndex < node->mNumMeshes; meshIndex++)
	{
		aiMesh* mesh = scene->mMeshes[node->mMeshes[meshIndex]];
		Meshes.push_back(ProcessMesh(scene, mesh));
	}
	//Afterward processing next child nodes
	for (int childIndex = 0; childIndex < node->mNumChildren; childIndex++)
	{
		ProcessNode(scene, node->mChildren[childIndex]);
	}
	std::println("{}", devider);
}

Mesh Model::ProcessMesh(const aiScene* scene, aiMesh* mesh)
{
	std::println("[RESOURCE] :    -- Processing Mesh {}", mesh->mName.C_Str());
	std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;

	for (int vertexIndex = 0; vertexIndex < mesh->mNumVertices; vertexIndex++)
	{
		Vertex vertex;

		vertex.Position.x = mesh->mVertices[vertexIndex].x;
		vertex.Position.y = mesh->mVertices[vertexIndex].y;
		vertex.Position.z = mesh->mVertices[vertexIndex].z;

		if (mesh->HasNormals())
		{
			vertex.Normal.x = mesh->mNormals[vertexIndex].x;
			vertex.Normal.y = mesh->mNormals[vertexIndex].y;
			vertex.Normal.z = mesh->mNormals[vertexIndex].z;
		}
		int uvChannel = -1;
		for (unsigned int i = 0; i < AI_MAX_NUMBER_OF_TEXTURECOORDS; i++) {
			if (mesh->HasTextureCoords(i)) {
				uvChannel = i;
				break; // Stop at the first channel that actually has data
			}
		}

		if (uvChannel != -1) {
			vertex.TexCoords.x = mesh->mTextureCoords[uvChannel][vertexIndex].x;
			vertex.TexCoords.y = mesh->mTextureCoords[uvChannel][vertexIndex].y;
		}
		else {
			// True fallback fallback if the mesh genuinely has no UV data at all
			vertex.TexCoords.x = 0.0f;
			vertex.TexCoords.y = 0.0f;
		}

		if (mesh->HasTangentsAndBitangents()) 
		{
			vertex.Tangent.x = mesh->mTangents[vertexIndex].x;
			vertex.Tangent.y = mesh->mTangents[vertexIndex].y;
			vertex.Tangent.z = mesh->mTangents[vertexIndex].z;
		}

		vertices.push_back(vertex);
	}
	for (int faceIndex = 0; faceIndex < mesh->mNumFaces; faceIndex++)
	{
		aiFace face = mesh->mFaces[faceIndex];
		for (int indiceIndex = 0; indiceIndex < face.mNumIndices; indiceIndex++)
		{
			indices.push_back(face.mIndices[indiceIndex]);
		}
	}

	aiMaterial* aiMat = scene->mMaterials[mesh->mMaterialIndex];
	MeshMaterial material;

	std::println("[RESOURCE] :     --- Loading Material {}", aiMat->GetName().C_Str());
	LoadMaterialTextures(aiMat, mesh, aiTextureType_DIFFUSE, material, "diffuse_mat");
	LoadMaterialTextures(aiMat, mesh, aiTextureType_OPACITY, material, "aplha_mat");

	return Mesh(vertices, indices, material.MaterialIndex);
}

void Model::LoadMaterialTextures(aiMaterial* mat, aiMesh* mesh, aiTextureType type, MeshMaterial& material, std::string typeName)
{
	bool skip = false;
	// Look for an existing material that has the EXACT same texture paths
	//for (size_t i = 0; i < m_Materials.size(); i++) {
	//	auto& meshMat = m_Materials[i];
	//	if (meshMat.Textures.size() != mat->GetTextureCount(type)) continue;

	//	bool allTexturesMatch = true;
	//	for (unsigned int j = 0; j < mat->GetTextureCount(type); j++) {
	//		aiString str;
	//		mat->GetTexture(type, j, &str);
	//		std::string filename = std::filesystem::path(str.C_Str()).filename().string();
	//		std::string texturePath = m_Directory + "/" + filename;

	//		if (meshMat.Textures[j].TexturePath != texturePath) {
	//			allTexturesMatch = false;
	//			break;
	//		}
	//	}

	//	if (allTexturesMatch) {
	//		material = meshMat;
	//		skip = true;
	//		break;
	//	}
	//}
	for (size_t i = 0; i < m_Materials.size(); i++) {
		auto& meshMat = m_Materials[i];

		if (meshMat.MaterialIndex == mesh->mMaterialIndex)
		{
			material = meshMat;
			skip = true;
			break;
		}
	}

	if (!skip) {
		material.MaterialIndex = mesh->mMaterialIndex;
		for (unsigned int i = 0; i < mat->GetTextureCount(type); i++)
		{
			aiString str;
			mat->GetTexture(type, i, &str);
			MeshTexture texture;
			std::string filename = std::filesystem::path(str.C_Str()).filename().string();

			texture.TexturePath = m_Directory + "/" + filename;
			texture.Type = typeName;
			material.Textures.push_back(texture);
		}
		m_Materials.push_back(material);
	}
}

uint32_t Model::TextureFromFile(std::string const& path)
{
	stbi_set_flip_vertically_on_load(m_FlipTextures);
	unsigned int textureID;
	glGenTextures(1, &textureID);

	int width, height, nrComponents;
	unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrComponents, 0);
	if (data)
	{
		GLenum format = GL_RED;
		if (nrComponents == 1)
			format = GL_RED;
		else if (nrComponents == 3)
			format = GL_RGB;
		else if (nrComponents == 4)
			format = GL_RGBA;

		glBindTexture(GL_TEXTURE_2D, textureID);
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		stbi_image_free(data);
	}
	else
	{
		std::println("Texture failed to load at path: {}", path);
		stbi_image_free(data);
	}

	return textureID;
}
