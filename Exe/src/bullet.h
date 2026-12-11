#pragma once

#include "Modules/Sprite/Sprite.h"

class Bullet : public Sprite::Sprite
{
public:
	Vec3::Vec3 direction;
	Animation::Animation* idleAnim;

	Bullet(Vec3::Vec3 direction, glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, TextureImporter::TextureImporter* textImporter, const char path[], int width, int height, ColorFormat::ColorFormat format, Animation::Animation* animation);
	~Bullet();
};

