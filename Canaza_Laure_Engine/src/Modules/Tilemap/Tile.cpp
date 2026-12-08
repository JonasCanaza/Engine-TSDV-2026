#include "Modules/Tilemap/tile.h"

namespace Tile
{
	Tile::Tile(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, TextureImporter::TextureImporter* textImporter, const char path[], int width, int height, ColorFormat::ColorFormat format, Animation::Animation* animation) : Sprite::Sprite(globalTRS, color, renderer, textImporter, path, width, height, format, animation)
	{

	}

	int Tile::GetId()
	{
		return id;
	}

	bool Tile::GetIsSolid()
	{
		return isWalkable;
	}

	void Tile::SetId(int newId)
	{
		this->id = newId;
	}

	void Tile::SetIsWalkable(bool newValue)
	{
		this->isWalkable = newValue;
	}

	Tile::~Tile()
	{

	}
}