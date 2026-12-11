#include "bullet.h"

Bullet::Bullet(Tilemap::Tilemap* tilemap, Vec3::Vec3 direction, glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, TextureImporter::TextureImporter* textImporter, const char path[], int width, int height, ColorFormat::ColorFormat format, Animation::Animation* animation) : Sprite(globalTRS, color, renderer, textImporter, path, width, height, format, animation)
{
	this->direction = direction;
	this->idleAnim = animation;
	this->tilemap = tilemap;
	this->textImporter = textImporter;
}

void Bullet::OnUpdate(float deltaTime)
{
	if (!shouldDestroy)
	{
		Update(deltaTime);
		Vec3::Vec3 move = direction * bulletSpeed * deltaTime;
		Translate(move.x, move.y, move.z);

		if (tilemap->CheckCollision(this))
		{
			shouldDestroy = true;
			PlayExplosion();
		}
	}

	if (explosionSprite != nullptr && explosionAnimation->GetIsRunning())
	{
		explosionSprite->Update(deltaTime);
	}
}

void Bullet::PlayExplosion()
{
	explosionAnimation = new Animation::Animation();
	explosionAnimation->AddFrame(257.f, 128.f, 15.f, 15.f, 400, 256, 0.15f, false);
	explosionAnimation->AddFrame(272.f, 128.f, 16.f, 16.f, 400, 256, 0.15f, false);
	explosionAnimation->AddFrame(287.f, 128.f, 16.f, 16.f, 400, 256, 0.15f, false);

	explosionAnimation->AddFrame(287.f, 128.f, 16.f, 16.f, 400, 256, 0.15f, false);
	explosionAnimation->AddFrame(272.f, 128.f, 16.f, 16.f, 400, 256, 0.15f, false);
	explosionAnimation->AddFrame(257.f, 128.f, 15.f, 15.f, 400, 256, 0.15f, false);

	explosionSprite = new Sprite(glm::mat4(1.0f), glm::vec4(1, 1, 1, 1), renderer, textImporter, "res/assets/NES - Battle City JPN - General Sprites.png", 400, 256, ColorFormat::ColorFormat::RGBA, explosionAnimation);

	Vec3::Vec3 position = GetPosition();
	explosionSprite->Translation(position.x, position.y, position.z);
	explosionSprite->Scale(100.f, 100.f, 1.f);

	explosionSprite->ChangeAnimation(explosionAnimation);
	explosionAnimation->RunAnimation();
}

Bullet::~Bullet()
{
	delete idleAnim;
	delete explosionAnimation;
	delete explosionSprite;
}