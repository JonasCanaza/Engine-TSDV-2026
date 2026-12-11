#include "Modules/Tilemap/tile.h"

namespace Tile
{
	Tile::Tile(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, int texture, UVFrame::UVFrame uvs, Animation::Animation* animation)
	{
		sprite = new Sprite::Sprite(globalTRS, color, renderer, texture, uvs, animation);
	}

	int Tile::GetId()
	{
		return id;
	}

	bool Tile::GetIsWalkable()
	{
		return isWalkable;
	}

	Sprite::Sprite* Tile::GetSprite()
	{
		return sprite;
	}

	void Tile::SetId(int newId)
	{
		this->id = newId;
	}

	void Tile::SetIsWalkable(bool newValue)
	{
		this->isWalkable = newValue;
	}

	void Tile::SetSprite(Sprite::Sprite* newSprite)
	{
		if (sprite != nullptr && sprite != newSprite)
		{
			delete sprite;
		}

		sprite = newSprite;
	}

	Tile::~Tile()
	{
		delete sprite;
	}
}