#pragma once

#include <vector>

#include "Modules/Entity/entity.h"
#include "Modules/Material/material.h"

namespace Entity2D
{
	using namespace Entity;

	class ENGINE_API Entity2D : public Entity
	{
	protected:
		Material::Material* material = nullptr;
		bool ownsMaterial = false;

	public:
		Entity2D(glm::mat4 globalTRS, Renderer::Renderer* renderer);
		Entity2D(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, const std::vector<float>& vertices, const std::vector<unsigned int>& indexes, const char* vertexShaderSource = nullptr, const char* fragmentShaderSource = nullptr);
		Entity2D(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, const std::vector<float>& vertices, const std::vector<unsigned int>& indexes, std::string vertexShaderSourcePath, std::string fragmentShaderSourcePath);
		Entity2D(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, const std::vector<float>& vertices, const std::vector<unsigned int>& indexes, Material::Material* material);

		Material::Material* GetMaterial();

		void SetMaterial(Material::Material* newMaterial);

		virtual ~Entity2D();
	};
}
