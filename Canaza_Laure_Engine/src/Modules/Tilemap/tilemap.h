#pragma once

#include <vector>

#include "Modules/Entity2D/entity_2d.h"
#include "Modules/Tilemap/tile.h"
#include "Defines/dll_define.h"

namespace Tilemap
{
	class ENGINE_API Tilemap : public Entity2D::Entity2D
	{
	private:

#pragma warning(push)
#pragma warning(disable: 4251)
		std::vector<Tile::Tile*> tiles;
		std::vector<Tile::Tile***> tileGrid;
#pragma warning(pop)

		unsigned int gridWidth = 0;
		unsigned int gridHeight = 0;

		float tileWidth = 0.f;
		float tileHeight = 0.f;

		unsigned int texture = 0;
		int textureWidth = 0;
		int textureHeight = 0;
		const char* texturePath = nullptr;

	public:
		Tilemap(glm::mat4 globalTRS, Renderer::Renderer* renderer);

		Tile::Tile* GetTile(unsigned int id);
		void SetTileInGrid(unsigned int layer, unsigned int col, unsigned int row, unsigned int id);
		void AddTile(Tile::Tile* tile);

		void Update(float deltaTime) override;
		void Draw() override;

		void ImportTilemap(std::string tilemapXML, const char* newTexturePath, TextureImporter::TextureImporter* textureImporter);

		bool CheckCollision(Entity* entity);

		~Tilemap();
	};
}

