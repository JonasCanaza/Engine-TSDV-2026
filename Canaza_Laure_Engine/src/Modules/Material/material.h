#pragma once

#include "ShaderProgram/shader_program.h"

#include "Defines/dll_define.h"

namespace Material
{
	class ENGINE_API Material
	{
	private:

		static const char* basicVertexShaderSource;
		static const char* basicFragmentShaderSource;

		Renderer::Renderer* renderer = nullptr;
		ShaderProgram::ShaderProgram* shader = nullptr;

		unsigned int modelLocation = 0;
		unsigned int viewLocation = 0;
		unsigned int projectionLocation = 0;

	public:
		Material(Renderer::Renderer* renderer, const char* vertexShaderSource = basicVertexShaderSource, const char* fragmentShaderSource = basicFragmentShaderSource);
		Material(Renderer::Renderer* renderer, std::string vertexShaderPath, std::string fragmentShaderPath);

		std::string GetShaderSourceFromFile(std::string filePath);

		void LoadShader(const char* vertexShaderSource, const char* fragmentShaderSource);
		void LoadShader(std::string vertexShaderSourcePath, std::string fragmentShaderSourcePath);

		ShaderProgram::ShaderProgram* GetShader();
		unsigned int GetModelLocation();
		unsigned int GetViewLocation();
		unsigned int GetProjectionLocation();

		~Material();
	};
}

