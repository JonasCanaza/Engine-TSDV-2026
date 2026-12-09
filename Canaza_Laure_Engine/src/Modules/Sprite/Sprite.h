#pragma once

#include "Modules/Entity2D/entity_2d.h"
#include "Modules/TextureImporter/texture_importer.h"
#include "color_format.h"
#include "Modules/Animation/animation.h"

namespace Sprite
{
	class ENGINE_API Sprite : public Entity2D::Entity2D
	{
	private:
		int texture = 0;
		Animation::Animation* animation = nullptr;
		AnimationFrame::AnimationFrame* currentFrame = nullptr;

	public:
		Sprite(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, TextureImporter::TextureImporter* textImporter, const char path[], int width, int height, ColorFormat::ColorFormat format, Animation::Animation* animation = nullptr, float uvs[] = nullptr);
		Sprite(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, TextureImporter::TextureImporter* textImporter, const char path[], int width, int height, ColorFormat::ColorFormat format, Material::Material* material, Animation::Animation* animation = nullptr, float uvs[] = nullptr);

		Sprite(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, int texture, float uvs[], Animation::Animation* animation = nullptr);
		Sprite(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, int texture, float uvs[], Material::Material* material, Animation::Animation* animation = nullptr);

		void SetUVs(float uvs[]);
		const std::vector<float> GetUVUpdatedVBO(float uvs[]);
		void AddFrame(float framePosX, float framePosY, float frameWidth, float frameHeight, float textWidth, float textHeight, float durationInSeconds, bool loops);
		void ChangeSprite(AnimationFrame::AnimationFrame* animationFrame);
		void ChangeAnimation(Animation::Animation* newAnimation);

		void Update(float deltaTime) override;
		void Draw() override;

		~Sprite();
	};

}

