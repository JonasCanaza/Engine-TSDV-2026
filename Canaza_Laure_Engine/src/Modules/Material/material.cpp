#include "Modules/Material/material.h"

#include <fstream>

#include "Exceptions/exceptions.h"

namespace Material
{
	const char* Material::basicVertexShaderSource = "#version 330 core\n"
		"layout (location = 0) in vec3 aPos;\n"
		"layout (location = 1) in vec4 aColor;\n"
		"layout (location = 2) in vec2 aTexCoord;\n"
		"uniform mat4 model;\n"
		"uniform mat4 view;\n"
		"uniform mat4 projection;\n"
		"out vec4 myColor;\n"
		"void main()\n"
		"{\n"
		"    gl_Position = projection * view * model * vec4(aPos, 1.0);\n"
		"    myColor = aColor;\n"
		"}\n";

	const char* Material::basicFragmentShaderSource = "#version 330 core\n"
		"in vec4 myColor;\n"
		"out vec4 FragColor;\n"
		"void main()\n"
		"{\n"
		"    FragColor = myColor;\n"
		"}\n";

	Material::Material(Renderer::Renderer* renderer, const char* vertexShaderSource, const char* fragmentShaderSource)
	{
		this->renderer = renderer;
		shader = new ShaderProgram::ShaderProgram(renderer, vertexShaderSource, fragmentShaderSource);

		modelLocation = renderer->CreateUniformLocation(shader->GetId(), "model");
		viewLocation = renderer->CreateUniformLocation(shader->GetId(), "view");
		projectionLocation = renderer->CreateUniformLocation(shader->GetId(), "projection");
	}

	Material::Material(Renderer::Renderer* renderer, std::string vertexShaderPath, std::string fragmentShaderPath)
	{
		this->renderer = renderer;

		shader = new ShaderProgram::ShaderProgram(renderer, GetShaderSourceFromFile(vertexShaderPath).c_str(), GetShaderSourceFromFile(fragmentShaderPath).c_str());

		modelLocation = renderer->CreateUniformLocation(shader->GetId(), "model");
		viewLocation = renderer->CreateUniformLocation(shader->GetId(), "view");
		projectionLocation = renderer->CreateUniformLocation(shader->GetId(), "projection");
	}

	std::string Material::GetShaderSourceFromFile(std::string filePath)
	{
		try
		{
			std::ifstream inputStream(filePath);

			if (inputStream.fail() || inputStream.bad() || !inputStream.good())
			{
				throw Exceptions::FailedToReadShaderSource("Failed to read shader source at: " + filePath);
			}

			std::string source = "";
			std::string currentLine = "";

			while (std::getline(inputStream, currentLine))
			{
				source += currentLine + "\n";
			}

			inputStream.close();

			return source;
		}
		catch (Exceptions::FailedToReadShaderSource error)
		{
			std::cout << error.What();
		}

		return "";
	}

	void Material::LoadShader(const char* vertexShaderSource, const char* fragmentShaderSource)
	{
		if (shader != nullptr)
		{
			delete shader;
		}

		shader = new ShaderProgram::ShaderProgram(renderer, vertexShaderSource, fragmentShaderSource);

		modelLocation = renderer->CreateUniformLocation(shader->GetId(), "model");
		viewLocation = renderer->CreateUniformLocation(shader->GetId(), "view");
		projectionLocation = renderer->CreateUniformLocation(shader->GetId(), "projection");
	}

	void Material::LoadShader(std::string vertexShaderSourcePath, std::string fragmentShaderSourcePath)
	{
		if (shader != nullptr)
		{
			delete shader;
		}

		shader = new ShaderProgram::ShaderProgram(renderer, GetShaderSourceFromFile(vertexShaderSourcePath).c_str(), GetShaderSourceFromFile(fragmentShaderSourcePath).c_str());

		modelLocation = renderer->CreateUniformLocation(shader->GetId(), "model");
		viewLocation = renderer->CreateUniformLocation(shader->GetId(), "view");
		projectionLocation = renderer->CreateUniformLocation(shader->GetId(), "projection");
	}

	ShaderProgram::ShaderProgram* Material::GetShader()
	{
		return shader;
	}

	unsigned int Material::GetModelLocation()
	{
		return modelLocation;
	}

	unsigned int Material::GetViewLocation()
	{
		return viewLocation;
	}

	unsigned int Material::GetProjectionLocation()
	{
		return projectionLocation;
	}


	Material::~Material()
	{
		delete shader;
	}
}
