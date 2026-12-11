#include "bullet.h"

Bullet::Bullet(Vec3::Vec3 direction, glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, TextureImporter::TextureImporter* textImporter, const char path[], int width, int height, ColorFormat::ColorFormat format, Animation::Animation* animation) : Sprite(globalTRS, color, renderer, textImporter, path, width, height, format, animation)
{
	this->direction = direction;
	this->idleAnim = animation;
}

Bullet::~Bullet()
{
	delete idleAnim;
}