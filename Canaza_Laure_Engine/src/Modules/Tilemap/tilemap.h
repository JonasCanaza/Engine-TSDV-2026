#pragma once

#include <vector>

#include "Modules/Entity2D/entity_2d.h"
#include "Modules/Tilemap/tile.h"

namespace Tilemap
{
	class Tilemap : public Entity2D::Entity2D
	{
	private:
		std::vector<Tile::Tile> tiles;
		std::vector<Tile::Tile**> tileGrid;

		unsigned int gridWidth = 0;
		unsigned int gridHeight = 0;

		float tileWidth = 0.f;
		float tileHeight = 0.f;

		unsigned int texture = 0;
		int textureWidth = 0;
		int textureHeight = 0;
		unsigned char* texturePath = nullptr;

	public:
		Tilemap(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, const std::vector<float>& vertices, const std::vector<unsigned int>& indexes, const char* vertexShaderSource, const char* fragmentShaderSource);

		Tile::Tile* GetTile(unsigned int id);
		void SetTileInGrid(unsigned int layer, unsigned int col, unsigned int row, unsigned int id);
		void AddTile(Tile::Tile tile);

		void Draw() override;

		void ImportTilemap(std::string tilemapXML, unsigned char* newTexturePath);

		~Tilemap();
	};
}

