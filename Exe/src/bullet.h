#pragma once

#include "Modules/Sprite/Sprite.h"
#include "Modules/Tilemap/tilemap.h"


class Bullet : public Sprite::Sprite
{
public:
	Vec3::Vec3 direction;
	float bulletSpeed = 800;
	Animation::Animation* idleAnim = nullptr;
	Tilemap::Tilemap* tilemap = nullptr;

	TextureImporter::TextureImporter* textImporter = nullptr;
	Animation::Animation* explosionAnimation = nullptr;
	Sprite* explosionSprite = nullptr;

	bool shouldDestroy = false;

	Bullet(Tilemap::Tilemap* tilemap, Vec3::Vec3 direction, glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, TextureImporter::TextureImporter* textImporter, const char path[], int width, int height, ColorFormat::ColorFormat format, Animation::Animation* animation);

	void OnUpdate(float deltaTime);
	void PlayExplosion();

	~Bullet();
};

