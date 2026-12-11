#pragma once

#include <vector>

#include "Modules/BaseGame/base_game.h"
#include "glm/geometric.hpp"
#include "Modules/Entity/entity.h"
#include "Star.h"
#include "Flipper.h"
#include "Modules/Animation/animation.h"
#include "Modules/Sprite/Sprite.h"
#include "Modules/Tilemap/tilemap.h"
#include "Vec3.h"

#include <string>

#include "bullet.h"

using namespace std;

namespace Game
{
	class Game : public BaseGame::BaseGame
	{
	private:
		std::vector<Entity::Entity*> entities;
		Tilemap::Tilemap* tilemap = nullptr;

		std::vector<Bullet*> bullets;

		const float playerSpeed = 300;

		float bulletSpawnDistance = 50;
		float bulletSpeed = 800;

		Sprite::Sprite* player;
		Sprite::Sprite* rock;

		Vec3::Vec3 direction;
		Vec3::Vec3 lastDirection;

		bool isPlayerMoving = false;
		bool isPlayerPushing = false;
		bool isPlayerCollidingRock = false;
		CollisionManager::CollisionSide collisionSide = CollisionManager::CollisionSide::None;
		Animation::Animation* idleAnimation = nullptr;
		Animation::Animation* moveUpAnimation = nullptr;
		Animation::Animation* moveLeftAnimation = nullptr;
		Animation::Animation* moveRightAnimation = nullptr;
		Animation::Animation* moveDownAnimation = nullptr;

		bool isDashing = false;

	public:
		Game();

		void OnInit() override;
		void OnUpdate(float deltaTime) override;

		void MoveEntity(Entity::Entity* entity, Vec3::Vec3 newPos);
		void PushRock(float deltaTime);
		void MoveBullets(float deltaTime);
		void HandleCollisions(Entity::Entity* entity);
		bool CheckEntityCollision(Entity::Entity* entity, CollisionManager::CollisionSide& collisionSide, std::vector<Entity::Entity*>& colliders);
		void PlayerInput(float deltaTime);
		void SpawnBullet();

		void OnDeinit() override;

		~Game();
	};
}

