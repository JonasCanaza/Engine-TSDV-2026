#include "Sprite.h"

namespace Sprite
{
	const char* vertexShaderSource = "#version 330 core\n"
		"layout (location = 0) in vec3 aPos;\n"
		"layout (location = 1) in vec4 aColor;\n"
		"layout (location = 2) in vec2 aTexCoord;\n"

		"uniform mat4 model;\n"
		"uniform mat4 view;\n"
		"uniform mat4 projection;\n"
		"out vec4 myColor;\n"
		"out vec2 texCoord;\n"
		"void main()\n"
		"{\n"
		"    gl_Position = projection * view * model * vec4(aPos, 1.0);\n"
		"    myColor = aColor;\n"
		"    texCoord = aTexCoord;\n"
		"}\n";

	const char* fragmentShaderSource = "#version 330 core\n"
		"in vec4 myColor;\n"
		"in vec2 texCoord;\n"
		"out vec4 FragColor;\n"
		"uniform sampler2D ourTexture;\n"
		"void main()\n"
		"{\n"
		"    FragColor = texture(ourTexture, texCoord) * myColor;\n"
		"}\n";

	static const std::vector<float> rectangleVerticesObj =
	{
	-0.5f, -0.5f, 0.0f,  1.0f, 1.0f, 1.0f, 1.0f,  0.0f, 0.0f,
	 0.5f, -0.5f, 0.0f,  1.0f, 1.0f, 1.0f, 1.0f,  1.0f, 0.0f,
	 0.5f,  0.5f, 0.0f,  1.0f, 1.0f, 1.0f, 1.0f,  1.0f, 1.0f,
	-0.5f,  0.5f, 0.0f,  1.0f, 1.0f, 1.0f, 1.0f,  0.0f, 1.0f
	};

	static const std::vector<unsigned int> rectangleIndexesObj =
	{
0,1,2,
2,3,0
	};

	Sprite::Sprite(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, TextureImporter::TextureImporter* textImporter, const char path[], int width, int height, ColorFormat::ColorFormat format, Animation::Animation* animation, UVFrame::UVFrame uvs) : Entity2D(globalTRS, color, renderer, GetUVUpdatedVBO(uvs, renderer), rectangleIndexesObj, vertexShaderSource, fragmentShaderSource)
	{
		texture = textImporter->ImportTexture(path, width, height, format);
		ownsTexture = true;
		this->animation = animation;
	}

	Sprite::Sprite(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, TextureImporter::TextureImporter* textImporter, const char path[], int width, int height, ColorFormat::ColorFormat format, Material::Material* material, Animation::Animation* animation, UVFrame::UVFrame uvs) : Entity2D(globalTRS, color, renderer, GetUVUpdatedVBO(uvs, renderer), rectangleIndexesObj, material)
	{
		texture = textImporter->ImportTexture(path, width, height, format);
		ownsTexture = true;
		this->animation = animation;
	}

	Sprite::Sprite(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, int texture, UVFrame::UVFrame uvs, Animation::Animation* animation) : Entity2D(globalTRS, color, renderer, GetUVUpdatedVBO(uvs, renderer), rectangleIndexesObj, vertexShaderSource, fragmentShaderSource)
	{
		this->texture = texture;
		this->animation = animation;
	}

	Sprite::Sprite(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, int texture, UVFrame::UVFrame uvs, Material::Material* material, Animation::Animation* animation) : Entity2D(globalTRS, color, renderer, GetUVUpdatedVBO(uvs, renderer), rectangleIndexesObj, material)
	{
		this->texture = texture;
		this->animation = animation;
	}

	void Sprite::SetUVs(UVFrame::UVFrame uvs)
	{
		vertices = GetUVUpdatedVBO(uvs, renderer);
		renderer->UpdateVBO(model.VBO, vertices);
	}

	const std::vector<float> Sprite::GetUVUpdatedVBO(UVFrame::UVFrame uvs, Renderer::Renderer* rendererReference)
	{
		std::vector<float> auxVec = std::vector<float>(rectangleVerticesObj);

		int stride = rendererReference->GetStride();

		for (int i = 0; i < 4; i++)
		{
			auxVec[7 + i * stride] = uvs.uvCoords[i].u;
			auxVec[8 + i * stride] = uvs.uvCoords[i].v;
		}

		return auxVec;
	}

	void Sprite::AddFrame(float framePosX, float framePosY, float frameWidth, float frameHeight, float textWidth, float textHeight, float durationInSeconds, bool loops)
	{
		if (animation == nullptr)
		{
			animation = new Animation::Animation();
			ownsAnimation = true;
		}

		animation->AddFrame(framePosX, framePosY, frameWidth, frameHeight, textWidth, textHeight, durationInSeconds, loops);
	}

	void Sprite::ChangeSprite(UVFrame::UVFrame* animationFrame)
	{
		int stride = renderer->GetStride();

		for (int i = 0; i < 4; i++)
		{
			vertices[stride * i + 7] = animationFrame->uvCoords[i].u;
			vertices[stride * i + 8] = animationFrame->uvCoords[i].v;
		}

		renderer->UpdateVBO(model.VBO, vertices);
	}

	void Sprite::ChangeAnimation(Animation::Animation* newAnimation)
	{
		if (animation == newAnimation)
		{
			return;
		}

		if (animation != newAnimation)
		{
			if (animation != nullptr)
			{
				animation->Restart();
			}

			if (ownsAnimation)
			{
				delete animation;
				ownsAnimation = false;
			}

			currentFrame = nullptr;
			animation = newAnimation;
		}
	}

	void Sprite::Update(float deltaTime)
	{
		if (animation != nullptr && animation->GetFramesCount() > 0)
		{
			animation->Update(deltaTime);

			UVFrame::UVFrame* animationCurrentFrame = animation->GetCurrentFrame();

			if (animationCurrentFrame != currentFrame)
			{
				currentFrame = animationCurrentFrame;
				ChangeSprite(currentFrame);
			}
		}

		Draw();
	}

	void Sprite::Draw()
	{
		renderer->DrawSprite(globalTRS, model.VAO, model.indexCount, material->GetShader()->GetId(), material->GetModelLocation(), material->GetViewLocation(), material->GetProjectionLocation(), texture);
	}

	Sprite::~Sprite()
	{
		if (ownsAnimation)
		{
			delete animation;
		}

		if (ownsTexture)
		{
			renderer->DestroyTexture(texture);
		}
	}
}