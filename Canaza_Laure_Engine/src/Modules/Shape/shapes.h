#pragma once

#include "Modules/Shape/shape.h"

#include <map>

namespace Shapes
{
	enum class FigureType
	{
		Triangle,
		Square
	};

	class ENGINE_API Figure : public Shape::Shape
	{
	private:

	public:
		Figure(glm::mat4 globalTRS, glm::vec4 color, FigureType figureType, Renderer::Renderer* renderer);
		Figure(glm::mat4 globalTRS, glm::vec4 color, FigureType figureType, Renderer::Renderer* renderer, Material::Material* material);

		std::vector<float> GetFigureVertices(FigureType figureType);
		std::vector<unsigned int> GetFigureIndexes(FigureType figureType);

		void Update(float deltaTime) override;
		void Draw() override;

		~Figure();
	};
}

