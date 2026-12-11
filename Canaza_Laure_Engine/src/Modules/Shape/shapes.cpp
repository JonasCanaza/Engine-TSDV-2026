#include "Modules/Shape/shapes.h"

namespace Shapes
{
	//equilatero
	//static const std::vector<float> verticesObj =
	//{
	//	0.0f,  0.577f, 0.0f,  1.0f, 0.0f, 0.0f, 1.0f,  
	//	-0.5f, -0.289f, 0.0f,  0.0f, 1.0f, 0.0f, 1.0f, 
	//	 0.5f, -0.289f, 0.0f,  0.0f, 0.0f, 1.0f, 1.0f
	//};

	static const std::vector<float> triangleVerticesObj =
	{
		0.0f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,0.0f,
			-0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,0.0f,
			0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,0.0f
	};

	static const std::vector<unsigned int> triangleIndexesObj =
	{
0,1,2
	};

	static const std::vector<float> squareVerticesObj =
	{
		-0.5f, 0.5f, 0.0f, 
		1.0f, 0.0f, 0.0f, 1.0f, 
		0.0f,0.0f,

		-0.5f, -0.5f, 0.0f, 
		0.0f, 1.0f, 0.0f,1.0f, 
		0.0f,0.0f,

		0.5f, -0.5f, 0.0f,
		0.0f, 0.0f, 1.0f, 1.0f, 
		0.0f,0.0f,

		0.5f, 0.5f, 0.0f,
		0.5f, 0.0f, 0.5f, 1.0f, 
		0.0f,0.0f,
	};

	static const std::vector<unsigned int> squareIndexesObj =
	{
0,1,2,
0,2,3
	};

	Figure::Figure(glm::mat4 globalTRS, glm::vec4 color, FigureType figureType, Renderer::Renderer* renderer) : Shape(globalTRS, color, renderer, GetFigureVertices(figureType), GetFigureIndexes(figureType))
	{

	}

	Figure::Figure(glm::mat4 globalTRS, glm::vec4 color, FigureType figureType, Renderer::Renderer* renderer, Material::Material* material) : Shape(globalTRS, color, renderer, GetFigureVertices(figureType), GetFigureIndexes(figureType), material)
	{

	}

	std::vector<float> Figure::GetFigureVertices(FigureType figureType)
	{
		switch (figureType)
		{
		case Shapes::FigureType::Triangle:
			return triangleVerticesObj;
			break;

		case Shapes::FigureType::Square:
			return squareVerticesObj;
			break;

		default:
			break;
		}

		return triangleVerticesObj;
	}

	std::vector<unsigned int> Figure::GetFigureIndexes(FigureType figureType)
	{
		switch (figureType)
		{
		case Shapes::FigureType::Triangle:
			return triangleIndexesObj;
			break;

		case Shapes::FigureType::Square:
			return squareIndexesObj;
			break;

		default:
			break;
		}

		return triangleIndexesObj;
	}

	void Figure::Update(float deltaTime)
	{
		deltaTime;
		Draw();
	}

	void Figure::Draw()
	{
		renderer->DrawShape(globalTRS, model.VAO, model.indexCount, material->GetShader()->GetId(), material->GetModelLocation(), material->GetViewLocation(), material->GetProjectionLocation());
	}

	Figure::~Figure()
	{

	}
}
