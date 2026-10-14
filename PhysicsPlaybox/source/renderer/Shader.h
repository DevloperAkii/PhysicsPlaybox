#pragma once
#include <variant>
#include <glm/glm.hpp>
#include <string>

using UniformValue = std::variant<int, float, glm::vec2, glm::vec3, glm::vec4, glm::mat4>;

enum class UniformType
{
	None = -1,
	Int,
	Float,
	Vec2,
	Vec3,
	Vec4,
	Mat4,
};

struct UniformData
{
	UniformType uniformType;
	std::string name;
	UniformValue value;

	std::string GetTypeString() 
	{
		switch (uniformType)
		{
		case UniformType::Int:
			return "Int";
			break;
		case UniformType::Float:
			return "Float";
			break;
		case UniformType::Vec2:
			return "Vec2";
			break;
		case UniformType::Vec3:
			return "Vec3";
			break;
		case UniformType::Vec4:
			return "Vec4";
			break;
		case UniformType::Mat4:
			return "Mat4";
			break;
		}
	}

	static UniformType GetTypeByString(std::string name) 
	{
		if(name == "Int")	return UniformType::Int;
		if(name == "Float") return UniformType::Float;
		if(name == "Vec2")  return UniformType::Vec2;
		if(name == "Vec3")  return UniformType::Vec3;
		if(name == "Vec4")  return UniformType::Vec4;
		if(name == "Mat4")  return UniformType::Mat4;
	}
};

class Shader
{
public:
	Shader();
	~Shader();
	void Bind();
	void UnBind();
	void Load(std::string const& shaderPath);

	void SetUniform(UniformType uniformType, std::string name, UniformValue value);
	void SetUniform(UniformData const& uniformData);
private:
	struct ShaderData
	{
		uint32_t vertexShader = 0;
		uint32_t fragmentShader = 0;
	};
private:

	//uint32_t CompileOpenGLShader(const unsigned int type, const std::string& file);
	ShaderData CompileOpenGLShader(const std::string shaderFile);
	uint32_t CreateOpenGLShader(const std::string shaderFile);
	uint32_t GetUnifromLocation(const std::string& name);
private:
	friend class Renderer;
	friend class ResourceManager;
	friend class MeshRenderer;

	std::string m_Path;

	uint32_t m_ShaderHandel = 0;
	uint32_t samplerCount = 0;

	bool m_Bounded = false;
	std::unordered_map<std::string, uint32_t> m_UnfiromLocationCache;
};