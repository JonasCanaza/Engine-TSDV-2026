#include "Game.h"

#include <iostream>

#include "Modules/Input/input.h"
#include "Vec3.h"

namespace Game
{
	Game::Game()
	{

	}

	float textWidth = 400;
	float textHeight = 256;

	void Game::OnInit()
	{
		idleAnimation = new Animation::Animation();
		idleAnimation->AddFrame(0.f, 0.f, 15.f, 15.f, textWidth, textHeight, 10.75f, true);

		Sprite::Sprite* playerSprite = new Sprite::Sprite(glm::mat4(1.0f), glm::vec4(1, 1, 1, 1), renderer, textImporter, "res/assets/NES - Battle City JPN - General Sprites.png", textWidth, textHeight, ColorFormat::ColorFormat::RGBA, idleAnimation);
		playerSprite->Scale(75.0f, 75.0f, 1.0f);
		playerSprite->Translation(850.0f, 400.0f, 0.0f);

		moveUpAnimation = new Animation::Animation();
		moveUpAnimation->AddFrame(0.f, 0.f, 15.f, 15.f, textWidth, textHeight, 0.75f, true);
		moveUpAnimation->AddFrame(16.f, 0.f, 15.f, 15.f, textWidth, textHeight, 0.75f, true);

		moveLeftAnimation = new Animation::Animation();
		moveLeftAnimation->AddFrame(33.f, 0.f, 15.f, 15.f, textWidth, textHeight, 0.75f, true);
		moveLeftAnimation->AddFrame(49.f, 0.f, 15.f, 15.f, textWidth, textHeight, 0.75f, true);

		moveRightAnimation = new Animation::Animation();
		moveRightAnimation->AddFrame(96.f, 0.f, 15.f, 15.f, textWidth, textHeight, 0.75f, true);
		moveRightAnimation->AddFrame(112.f, 0.f, 15.f, 15.f, textWidth, textHeight, 0.75f, true);

		moveDownAnimation = new Animation::Animation();
		moveDownAnimation->AddFrame(64.f, 0.f, 15.f, 15.f, textWidth, textHeight, 0.75f, true);
		moveDownAnimation->AddFrame(80.f, 0.f, 15.f, 15.f, textWidth, textHeight, 0.75f, true);

		player = playerSprite;

		idleAnimation->RunAnimation();

		Tilemap::Tilemap* tilemap = new Tilemap::Tilemap(glm::mat4(1.0f), renderer);
		tilemap->Translate(-120.f, -200.f, 0.f);
		tilemap->Scale(5.f, 5.f, 1.f);
		tilemap->ImportTilemap("res/raw/tilemap.tmx", "res/assets/NES - Battle City JPN - General Sprites.png", textImporter);

		this->tilemap = tilemap;

		entities.push_back(tilemap);
		entities.push_back(playerSprite);
	}

	void Game::OnUpdate(float deltaTime)
	{
		if (direction.x > 0.5f)
		{
			player->ChangeAnimation(moveRightAnimation);
			moveRightAnimation->RunAnimation();
			lastDirection = direction;
		}
		else if (direction.x < -0.5f)
		{
			player->ChangeAnimation(moveLeftAnimation);
			moveLeftAnimation->RunAnimation();
			lastDirection = direction;
		}
		else if (direction.y > 0.5f)
		{
			player->ChangeAnimation(moveDownAnimation);
			moveDownAnimation->RunAnimation();
			lastDirection = direction;
		}
		else if (direction.y < -0.5f)
		{
			player->ChangeAnimation(moveUpAnimation);
			moveUpAnimation->RunAnimation();
			lastDirection = direction;
		}
		else
		{
			//player->ChangeAnimation(idleAnimation);
			//idleAnimation->RunAnimation();
		}

		PlayerInput(deltaTime);

		HandleCollisions(player);

		for (int i = 0; i < entities.size(); i++)
		{
			entities[i]->Update(deltaTime);
		}

		MoveBullets(deltaTime);
	}

	void Game::PushRock(float deltaTime)
	{
		Vec3::Vec3 pushDirection;
		float pushForce = 50;
		switch (collisionSide)
		{
		case CollisionManager::CollisionSide::Top:
			pushDirection = Vec3::Vec3(0.f, 1.f, 0.f);
			break;

		case CollisionManager::CollisionSide::Bottom:
			pushDirection = Vec3::Vec3(0.f, -1.f, 0.f);
			break;

		case CollisionManager::CollisionSide::Left:
			pushDirection = Vec3::Vec3(1.f, 0.f, 0.f);
			break;

		case CollisionManager::CollisionSide::Right:
			pushDirection = Vec3::Vec3(-1.f, 0.f, 0.f);
			break;

		default:
			pushDirection = Vec3::Vec3(0.f, 0.f, 0.f);
			break;
		}

		if (pushDirection.x != 0 || pushDirection.y != 0 || pushDirection.z != 0)
		{
			pushDirection = pushDirection * pushForce;
			rock->Translate(pushDirection.x * deltaTime, pushDirection.y * deltaTime, pushDirection.z * deltaTime);
		}
	}

	void Game::MoveBullets(float deltaTime)
	{
		for (int i = 0; i < bullets.size(); i++)
		{
			bullets[i]->Update(deltaTime);
			Vec3::Vec3 direction = bullets[i]->direction;
			Vec3::Vec3 move = direction * bulletSpeed * deltaTime;
			bullets[i]->Translate(move.x, move.y, move.z);
		}
	}

	void Game::HandleCollisions(Entity::Entity* entity)
	{
		for (int i = 0; i < entities.size(); i++)
		{
			if (entities[i] == entity || entities[i] == tilemap)
			{
				continue;
			}

			Vec3::Vec3 intersection;

			if (collisionManager->AreColliding(entity, entities[i], intersection))
			{
				Vec3::Vec3 entityPos = entity->GetAABBPos();
				Vec3::Vec3 colliderPos = entities[i]->GetAABBPos();

				int xDir = entityPos.x < colliderPos.x ? -1 : 1;
				int yDir = entityPos.y < colliderPos.y ? -1 : 1;

				if (intersection.x < intersection.y)
				{
					entity->Translate(intersection.x > 0.f ? intersection.x * xDir : 0.f,
						0.f,
						0.f);
				}
				else
				{
					entity->Translate(0.f,
						intersection.y > 0.f ? intersection.y * yDir : 0.f,
						0.f);
				}
			}
		}
	}

	void Game::MoveEntity(Entity::Entity* entity, Vec3::Vec3 addPos)
	{
		Vec3::Vec3 entityPos = entity->GetAABBPos();
		Vec3::Vec3 entityExtents = entity->GetAABBSize();

		float minExtent = std::min(entityExtents.x, entityExtents.y) * 0.5f;

		float distance = std::sqrt(addPos.x * addPos.x + addPos.y * addPos.y);

		if (distance <= 0)
		{
			return;
		}

		int steps = std::max(1, static_cast<int>(std::ceil(distance / minExtent)));

		Vec3::Vec3 stepSize = Vec3::Vec3(addPos.x / steps, addPos.y / steps, addPos.z / steps);

		for (int i = 0; i < steps; i++)
		{
			entity->Translate(stepSize.x, 0.f, 0.f);

			if (tilemap->CheckCollision(entity))
			{
				entity->Translate(-stepSize.x, 0.f, 0.f);
			}

			entity->Translate(0.f, stepSize.y, 0.f);

			if (tilemap->CheckCollision(entity))
			{
				entity->Translate(0.f, -stepSize.y, 0.f);
			}
		}
	}

	bool Game::CheckEntityCollision(Entity::Entity* entity, CollisionManager::CollisionSide& collisionSide, std::vector<Entity::Entity*>& colliders)
	{
		bool result = false;
		for (int i = 0; i < entities.size(); i++)
		{
			if (entities[i] == entity || entities[i] == tilemap)
			{
				continue;
			}

			Vec3::Vec3 intersection;

			if (collisionManager->AreColliding(entity, entities[i], intersection, collisionSide))
			{
				Vec3::Vec3 playerPos = entity->GetAABBPos();
				Vec3::Vec3 colliderPos = entities[i]->GetAABBPos();

				int xDir = playerPos.x < colliderPos.x ? -1 : 1;
				int yDir = playerPos.y < colliderPos.y ? -1 : 1;

				if (intersection.x < intersection.y)
				{
					entity->Translate(intersection.x > 0.f ? intersection.x * xDir : 0.f,
						0.f,
						0.f);
					result = true;
					colliders.push_back(entities[i]);
				}
				else
				{
					entity->Translate(0.f,
						intersection.y > 0.f ? intersection.y * yDir : 0.f,
						0.f);
					result = true;
					colliders.push_back(entities[i]);
				}
			}
		}

		return result;
	}

	void Game::PlayerInput(float deltaTime)
	{
		direction.x = 0.f;
		direction.y = 0.f;
		direction.z = 0.f;

		isPlayerMoving = false;

		if (input->GetIsKeyDown(EngineInputs::EngineInput::ENGINE_KEY_W))
		{
			direction.y = -1.f;
			isPlayerMoving = true;
		}
		else if (input->GetIsKeyDown(EngineInputs::EngineInput::ENGINE_KEY_S))
		{
			direction.y = 1.f;
			isPlayerMoving = true;
		}

		if (input->GetIsKeyDown(EngineInputs::EngineInput::ENGINE_KEY_A))
		{
			direction.x = -1.f;
			isPlayerMoving = true;
		}
		else if (input->GetIsKeyDown(EngineInputs::EngineInput::ENGINE_KEY_D))
		{
			direction.x = 1.f;
			isPlayerMoving = true;
		}

		if (input->GetIsKeyPressed(EngineInput::ENGINE_KEY_SPACE))
		{
			SpawnBullet();
		}

		Vec3::Vec3 movingDir = Vec3::Vec3::GetNormalized(direction) * (playerSpeed * deltaTime);
		MoveEntity(player, movingDir);
	}

	void Game::SpawnBullet()
	{

		Animation::Animation* newIdleAnimation = new Animation::Animation();

		if (lastDirection.x > 0.5f)
		{
			newIdleAnimation->AddFrame(346.f, 101.f, 5.f, 5.f, textWidth, textHeight, 10.75f, false);
		}
		else if (lastDirection.x < -0.5f)
		{
			newIdleAnimation->AddFrame(322.f, 107.f, 10.f, 5.f, textWidth, textHeight, 10.75f, false);
		}
		else if (lastDirection.y > 0.5f)
		{
			newIdleAnimation->AddFrame(322.f, 107.f, 10.f, 5.f, textWidth, textHeight, 10.75f, false);
		}
		else if (lastDirection.y < -0.5f)
		{
			newIdleAnimation->AddFrame(322.f, 107.f, 10.f, 5.f, textWidth, textHeight, 10.75f, false);
		}
		else
		{
			newIdleAnimation->AddFrame(322.f, 107.f, 10.f, 5.f, textWidth, textHeight, 10.75f, false);
		}

		Vec3::Vec3 playerPos = player->GetPosition();
		playerPos = playerPos + lastDirection * bulletSpawnDistance;

		Bullet* bullet = new Bullet(lastDirection.GetNormalized(lastDirection), glm::mat4(1.0f), glm::vec4(1, 1, 1, 1), renderer, textImporter, "res/assets/NES - Battle City JPN - General Sprites.png", textWidth, textHeight, ColorFormat::ColorFormat::RGBA, newIdleAnimation);
		bullet->Translation(playerPos.x, playerPos.y, playerPos.z);
		bullet->Scale(15, 15, 1.f);

		bullet->ChangeAnimation(newIdleAnimation);
		newIdleAnimation->RunAnimation();

		bullets.push_back(bullet);
	}

	void Game::OnDeinit()
	{
		for (int i = 0; i < entities.size(); i++)
		{
			delete entities[i];
		}

		for (int i = 0; i < bullets.size(); i++)
		{
			delete bullets[i];
		}

		delete idleAnimation;
		delete moveUpAnimation;
		delete moveDownAnimation;
		delete moveLeftAnimation;
		delete moveRightAnimation;
	}

	Game::~Game()
	{

	}
}