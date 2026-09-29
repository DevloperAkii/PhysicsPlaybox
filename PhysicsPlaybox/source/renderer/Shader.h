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

	std::string m_Path;

	uint32_t m_ShaderHandel = 0;
	uint32_t samplerCount = 0;

	bool m_Bounded = false;
	std::unordered_map<std::string, uint32_t> m_UnfiromLocationCache;
};