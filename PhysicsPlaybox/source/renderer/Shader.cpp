#include "Shader.h"

#include <glad/glad.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <glm/gtc/type_ptr.hpp>
#include <print>

#include "Renderer.h"

#define glCheckError() glCheckError_(__FILE__, __LINE__) 

Shader::Shader()
{
}

Shader::~Shader()
{

}

void Shader::Bind()
{
	glUseProgram(m_ShaderHandel); glCheckError();
}

void Shader::UnBind()
{
	glUseProgram(0); glCheckError();
}

void Shader::Load(std::string const& shaderPath)
{
	m_ShaderHandel = CreateOpenGLShader(shaderPath);
	m_Path = shaderPath;
}

void Shader::SetUniform(UniformType uniformType, std::string name, UniformValue value)
{
	switch (uniformType)
	{
	case UniformType::None:
		break;
	case UniformType::Int:
		if (std::holds_alternative<int>(value))
		{
			int i = std::get<int>(value);
			glUniform1i(GetUnifromLocation(name), i); glCheckError();
		}
		break;
	case UniformType::Float:
		if (std::holds_alternative<float>(value))
		{
			float f = std::get<float>(value);
			glUniform1f(GetUnifromLocation(name), f); glCheckError();
		}
		break;
	case UniformType::Vec2:
		if (std::holds_alternative<glm::vec2>(value))
		{
			glm::vec2 vec2 = std::get<glm::vec2>(value);
			glUniform2f(GetUnifromLocation(name), vec2.x, vec2.y); glCheckError();
		}
		break;
	case UniformType::Vec3:
		if (std::holds_alternative<glm::vec3>(value))
		{
			glm::vec3 vec3 = std::get<glm::vec3>(value);
			glUniform3f(GetUnifromLocation(name), vec3.x, vec3.y, vec3.z); glCheckError();
		}
		break;
	case UniformType::Vec4:
		if (std::holds_alternative<glm::vec4>(value))
		{
			glm::vec3 vec4 = std::get<glm::vec4>(value);
			glUniform4f(GetUnifromLocation(name), vec4.x, vec4.y, vec4.z, vec4.z);
		}
		break;
	case UniformType::Mat4:
		if (std::holds_alternative<glm::mat4>(value))
		{
			glUniformMatrix4fv(GetUnifromLocation(name), 1, GL_FALSE, glm::value_ptr(std::get<glm::mat4>(value))); glCheckError();
		}
		break;
	}
}

void Shader::SetUniform(UniformData const& uniformData)
{
	SetUniform(uniformData.uniformType, uniformData.name, uniformData.value);
}

Shader::ShaderData Shader::CompileOpenGLShader(const std::string shaderFile)
{
	std::ifstream stream;

	stream.exceptions(std::ifstream::failbit | std::ifstream::badbit);


	enum ShaderType
	{
		None = -1,
		VertexShader = 0,
		FragmentShader = 1,
	};

	std::string vertexShaderSource, fragmentShaderSource;

	try
	{
		stream.open(shaderFile);

		std::stringstream shaderStream;

		shaderStream << stream.rdbuf();

		std::string line;
		ShaderType type = ShaderType::None;

		while (std::getline(shaderStream, line))
		{
			if (line == "#vertex shader")
			{
				type = VertexShader;
				continue;
			}
			if (line == "#fragment shader")
			{
				type = FragmentShader;
				continue;
			}
			switch (type)
			{
			case VertexShader:
				vertexShaderSource += line;
				vertexShaderSource += "\n";
				break;
			case FragmentShader:
				fragmentShaderSource += line;
				fragmentShaderSource += "\n";
				break;
			}
		}

		stream.close();

		//std::string textureSamplerWord = "sampler2D";
		//std::string cubemapSamplerWord = "samplerCube";
		//size_t textureSamplerPos = source.find(textureSamplerWord, 0);
		//size_t cubemapSamplerPos = source.find(cubemapSamplerWord, 0);
		//while (textureSamplerPos != std::string::npos || cubemapSamplerPos != std::string::npos)
		//{
		//	samplerCount++;
		//	if(textureSamplerPos != std::string::npos)
		//		textureSamplerPos = source.find(textureSamplerWord, textureSamplerPos + static_cast<int>(textureSamplerWord.length())); // 9 is the length of "sampler2D"	
		//	if(cubemapSamplerPos != std::string::npos)
		//		cubemapSamplerPos = source.find(cubemapSamplerWord, cubemapSamplerPos + static_cast<int>(cubemapSamplerWord.length())); // 9 is the length of "sampler2D"
		//		
		//}
	}
	catch (std::ifstream::failure& e)
	{
		std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << e.what() << std::endl;
	}


	int result;
	ShaderData data;

	data.vertexShader = glCreateShader(GL_VERTEX_SHADER); glCheckError();
	const char* src = vertexShaderSource.c_str();
	glShaderSource(data.vertexShader, 1, &src, nullptr); glCheckError();
	glCompileShader(data.vertexShader); glCheckError();

	(glGetShaderiv(data.vertexShader, GL_COMPILE_STATUS, &result)); glCheckError();
	if (result == GL_FALSE) {
		int lenght;
		glGetShaderiv(data.vertexShader, GL_INFO_LOG_LENGTH, &lenght); glCheckError();
		char* message = (char*)(alloca(lenght * sizeof(char)));
		(glGetShaderInfoLog(data.vertexShader, lenght, &lenght, message)); glCheckError();
		std::cout << "Failed to compile Vertex Shader!" << std::endl;
		std::cout << message << std::endl;
		glDeleteShader(data.vertexShader); glCheckError();
	}

	data.fragmentShader = glCreateShader(GL_FRAGMENT_SHADER); glCheckError();
	src = fragmentShaderSource.c_str();
	glShaderSource(data.fragmentShader, 1, &src, nullptr); glCheckError();
	glCompileShader(data.fragmentShader); glCheckError();

	(glGetShaderiv(data.fragmentShader, GL_COMPILE_STATUS, &result)); glCheckError();
	if (result == GL_FALSE) {
		int lenght;
		glGetShaderiv(data.fragmentShader, GL_INFO_LOG_LENGTH, &lenght); glCheckError();
		char* message = (char*)(alloca(lenght * sizeof(char)));
		(glGetShaderInfoLog(data.fragmentShader, lenght, &lenght, message)); glCheckError();
		std::cout << "Failed to compile Fragment Shader!" << std::endl;
		std::cout << message << std::endl;
		glDeleteShader(data.fragmentShader); glCheckError();
	}

	return data;
}

uint32_t Shader::CreateOpenGLShader(const std::string shaderFile)
{
	unsigned int program = glCreateProgram();
	ShaderData data = CompileOpenGLShader(shaderFile);

	glAttachShader(program, data.vertexShader); glCheckError();
	glAttachShader(program, data.fragmentShader); glCheckError();

	glLinkProgram(program); glCheckError();
	glValidateProgram(program); glCheckError();

	glDeleteShader(data.vertexShader); glCheckError();
	glDeleteShader(data.fragmentShader); glCheckError();

	return program;
}

uint32_t Shader::GetUnifromLocation(const std::string& name) {

	if (m_UnfiromLocationCache.find(name) != m_UnfiromLocationCache.end()) {
		return m_UnfiromLocationCache[name];
	}

	int location = glGetUniformLocation(m_ShaderHandel, name.c_str()); glCheckError();
	if (location == -1) {
		std::cout << "[WARNING]" << name.c_str() << " dose not exist!" << std::endl;
	}
	m_UnfiromLocationCache[name] = location;
	return location;
}