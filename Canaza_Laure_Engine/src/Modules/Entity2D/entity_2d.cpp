#include "Modules/Entity2D/entity_2d.h"

namespace Entity2D
{
	Entity2D::Entity2D(glm::mat4 globalTRS, Renderer::Renderer* renderer) : Entity(globalTRS, renderer)
	{

	}

	Entity2D::Entity2D(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, const std::vector<float>& vertices, const std::vector<unsigned int>& indexes, const char* vertexShaderSource, const char* fragmentShaderSource) : Entity(globalTRS, color, renderer, vertices, indexes)
	{
		if (vertexShaderSource != nullptr && fragmentShaderSource != nullptr)
		{
			this->material = new Material::Material(renderer, vertexShaderSource, fragmentShaderSource);
		}
		else
		{
			this->material = new Material::Material(renderer);
		}
		ownsMaterial = true;
	}

	Entity2D::Entity2D(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, const std::vector<float>& vertices, const std::vector<unsigned int>& indexes, std::string vertexShaderSourcePath, std::string fragmentShaderSourcePath) : Entity(globalTRS, color, renderer, vertices, indexes)
	{
		this->material = new Material::Material(renderer, vertexShaderSourcePath, fragmentShaderSourcePath);
		ownsMaterial = true;
	}

	Entity2D::Entity2D(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, const std::vector<float>& vertices, const std::vector<unsigned int>& indexes, Material::Material* material) : Entity(globalTRS, color, renderer, vertices, indexes)
	{
		this->material = material;
		ownsMaterial = false;
	}

	Material::Material* Entity2D::GetMaterial()
	{
		return material;
	}

	void Entity2D::SetMaterial(Material::Material* newMaterial)
	{
		if (ownsMaterial)
		{
			delete material;
		}

		this->material = newMaterial;
		ownsMaterial = false;
	}

	Entity2D::~Entity2D()
	{
		if (ownsMaterial)
		{
			delete this->material;
		}

		renderer->DestroyModel(model);
	}
}