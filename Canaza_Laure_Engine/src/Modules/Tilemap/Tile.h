#pragma once

#include "Modules/Sprite/Sprite.h"

namespace Tile
{
	class Tile : public Sprite::Sprite
	{
	private:
		unsigned int id = 0;
		bool isWalkable = false;

	public:
		Tile(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, TextureImporter::TextureImporter* textImporter, const char path[], int width, int height, ColorFormat::ColorFormat format, Animation::Animation* animation = nullptr);

		int GetId();
		bool GetIsSolid();

		void SetId(int newId);
		void SetIsWalkable(bool newValue);

		~Tile();
	};
}

