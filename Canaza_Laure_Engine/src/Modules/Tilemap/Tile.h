#pragma once

#include "Modules/Sprite/Sprite.h"

namespace Tile
{
	class ENGINE_API Tile
	{
	private:
		unsigned int id = 0;
		bool isWalkable = false;
		Sprite::Sprite* sprite = nullptr;

	public:
		Tile(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, int texture, UVFrame::UVFrame uvs, Animation::Animation* animation = nullptr);

		int GetId();
		bool GetIsWalkable();
		Sprite::Sprite* GetSprite();

		void SetId(int newId);
		void SetIsWalkable(bool newValue);
		void SetSprite(Sprite::Sprite* sprite);

		~Tile();
	};
}

