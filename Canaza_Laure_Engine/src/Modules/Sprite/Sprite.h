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
		bool ownsAnimation = false;
		bool ownsTexture = false;
		UVFrame::UVFrame* currentFrame = nullptr;

	public:
		Sprite(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, TextureImporter::TextureImporter* textImporter, const char path[], int width, int height, ColorFormat::ColorFormat format, Animation::Animation* animation = nullptr, UVFrame::UVFrame uvs = UVFrame::UVFrame());
		Sprite(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, TextureImporter::TextureImporter* textImporter, const char path[], int width, int height, ColorFormat::ColorFormat format, Material::Material* material, Animation::Animation* animation = nullptr, UVFrame::UVFrame uvs = UVFrame::UVFrame());

		Sprite(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, int texture, UVFrame::UVFrame uvs, Animation::Animation* animation = nullptr);
		Sprite(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, int texture, UVFrame::UVFrame uvs, Material::Material* material, Animation::Animation* animation = nullptr);

		void SetUVs(UVFrame::UVFrame uvs);
		const std::vector<float> GetUVUpdatedVBO(UVFrame::UVFrame uvs, Renderer::Renderer* rendererReference);
		void AddFrame(float framePosX, float framePosY, float frameWidth, float frameHeight, float textWidth, float textHeight, float durationInSeconds, bool loops);
		void ChangeSprite(UVFrame::UVFrame* animationFrame);
		void ChangeAnimation(Animation::Animation* newAnimation);

		void Update(float deltaTime) override;
		void Draw() override;

		~Sprite();
	};

}

