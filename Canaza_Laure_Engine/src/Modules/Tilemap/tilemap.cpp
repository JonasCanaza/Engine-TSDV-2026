#include "Modules/Tilemap/tilemap.h"

#include <iostream>
#include <sstream>

#include "Tinyxml2/tinyxml2.h"

#include "Exceptions/exceptions.h"

namespace Tilemap
{
	Tilemap::Tilemap(glm::mat4 globalTRS, Renderer::Renderer* renderer) : Entity2D::Entity2D(globalTRS, renderer)
	{
		this->renderer = renderer;
	}

	Tile::Tile* Tilemap::GetTile(unsigned int id)
	{
		if (id > 0 && id <= tiles.size())
		{
			return tiles[id - 1];
		}

		return nullptr;
	}

	void Tilemap::SetTileInGrid(unsigned int layer, unsigned int col, unsigned int row, unsigned int id)
	{
		Tile::Tile* tile = GetTile(id);

		if (tile != nullptr)
		{
			tileGrid[layer][col][row] = tile;
		}
	}

	void Tilemap::AddTile(Tile::Tile* tile)
	{
		tiles.push_back(tile);
	}

	void Tilemap::Update(float deltaTime)
	{
		deltaTime;
		Draw();
	}

	void Tilemap::Draw()
	{
		for (int i = 0; i < tileGrid.size(); i++)
		{
			for (unsigned int y = 0; y < gridHeight; y++)
			{
				for (unsigned int x = 0; x < gridWidth; x++)
				{
					Tile::Tile* tile = tileGrid[i][y][x];

					if (tile != nullptr)
					{
						Sprite::Sprite* sprite = tile->GetSprite();

						sprite->Translation(x * tileWidth + tileWidth * 0.5f, y * tileHeight + tileHeight * 0.5f, 0.f);
						sprite->Scale(tileWidth, tileHeight, 1.f);
						sprite->SetGlobalTRS(globalTRS * sprite->GetGlobalTRS());

						sprite->Draw();
					}
				}
			}
		}
	}

	void Tilemap::ImportTilemap(std::string tilemapXML, const char* newTexturePath, TextureImporter::TextureImporter* textureImporter)
	{
		try
		{
			tinyxml2::XMLDocument doc;
			tinyxml2::XMLError errorHandler;

			errorHandler = doc.LoadFile(tilemapXML.c_str());

			if (errorHandler == tinyxml2::XML_ERROR_FILE_NOT_FOUND)
			{
				throw Exceptions::ImportTilemapFailed("Tilemap file not found");
			}
			else if (errorHandler == tinyxml2::XML_ERROR_FILE_COULD_NOT_BE_OPENED)
			{
				throw Exceptions::ImportTilemapFailed("Tilemap file found but could not be opened");
			}

			tinyxml2::XMLElement* mapNode = doc.FirstChildElement("map");

			if (mapNode == nullptr)
			{
				throw Exceptions::ImportTilemapFailed("Couldnt find map element in: " + tilemapXML);
			}

			tinyxml2::XMLElement* tilesetNode = mapNode->FirstChildElement("tileset");

			if (tilesetNode == nullptr)
			{
				throw Exceptions::ImportTilemapFailed("Couldnt find tileset element in: " + tilemapXML);
			}

			gridWidth = static_cast<unsigned int>(mapNode->FloatAttribute("width"));
			gridHeight = static_cast<unsigned int>(mapNode->FloatAttribute("height"));

			tileWidth = mapNode->FloatAttribute("tilewidth");
			tileHeight = mapNode->FloatAttribute("tileheight");

			int tileCount = tilesetNode->IntAttribute("tilecount");
			int columns = tilesetNode->IntAttribute("columns");
			int rows = tileCount / columns;

			textureWidth = tilesetNode->FirstChildElement("image")->IntAttribute("width");
			textureHeight = tilesetNode->FirstChildElement("image")->IntAttribute("height");

			texture = textureImporter->ImportTexture(newTexturePath, textureWidth, textureHeight, ColorFormat::ColorFormat::RGBA);

			texturePath = newTexturePath;

			float tileX = 0.f;
			float tileY = 0.f;

			int id = 1;

			for (int i = 0; i < rows; i++)
			{
				for (int j = 0; j < columns; j++)
				{
					float uvs[8];

					uvs[0] = tileX / textureWidth;
					uvs[1] = tileY / textureHeight;

					uvs[2] = (tileX + tileWidth) / textureWidth;
					uvs[3] = tileY / textureHeight;

					uvs[4] = (tileX + tileWidth) / textureWidth;
					uvs[5] = (tileY + tileHeight) / textureHeight;

					uvs[6] = tileX / textureWidth;
					uvs[7] = (tileY + tileHeight) / textureHeight;

					tileX += tileWidth;

					Tile::Tile* newTile = new Tile::Tile(glm::mat4(1.0f), glm::vec4(1, 1, 1, 1), renderer, texture, uvs);
					newTile->SetId(id);
					AddTile(newTile);

					id++;
				}
				tileX = 0;
				tileY += tileHeight;
			}

			tinyxml2::XMLElement* eachTile = tilesetNode->FirstChildElement("tile");

			while (eachTile)
			{
				int eachTileId = eachTile->IntAttribute("id");
				tinyxml2::XMLElement* property = eachTile->FirstChildElement("properties")->FirstChildElement("property");
				std::string propertyName = property->Attribute("value");

				tiles[eachTileId]->SetIsWalkable(propertyName == "true");

				eachTile = eachTile->NextSiblingElement("tile");
			}

			tinyxml2::XMLElement* layer = mapNode->FirstChildElement("layer");

			if (layer == NULL)
			{
				throw Exceptions::ImportTilemapFailed("Couldnt load any layer in: " + tilemapXML);
			}

			int layerCount = 0;

			while (layer)
			{
				tinyxml2::XMLElement* data = layer->FirstChildElement("data");

				if (data == NULL)
				{
					throw Exceptions::ImportTilemapFailed("Couldnt load data from layer: " + std::to_string(layerCount) + " in: " + tilemapXML);
				}

				Tile::Tile*** newTileGrid = new Tile::Tile * *[gridHeight];

				for (unsigned int i = 0; i < gridHeight; i++)
				{
					newTileGrid[i] = new Tile::Tile * [gridWidth]();
				}

				tileGrid.push_back(newTileGrid);

				if (data != nullptr)
				{
					const char* csvData = data->GetText();

					if (csvData != nullptr)
					{
						std::stringstream stringStream(csvData);
						std::string token;
						std::vector<unsigned int> tileIds;

						while (std::getline(stringStream, token, ','))
						{
							tileIds.push_back(static_cast<unsigned int>(std::stoul(token)));
						}

						unsigned int index = 0;

						for (unsigned int y = 0; y < gridHeight; y++)
						{
							for (unsigned int x = 0; x < gridWidth; x++)
							{
								if (tileIds[index] != 0)
								{
									SetTileInGrid(layerCount, y, x, tileIds[index]);
								}

								index++;
							}
						}
					}
				}

				layerCount++;
				layer = layer->NextSiblingElement("layer");
			}
		}
		catch (Exceptions::ImportTilemapFailed data)
		{
			std::cout << data.What();
		}
	}

	bool Tilemap::CheckCollision(Entity* entity)
	{
		Vec3::Vec3 entityAABBPosition = entity->GetAABBPos();
		Vec3::Vec3 entityAABBExtents = entity->GetAABBSize();
		Vec3::Vec3 tilemapPosition = GetPosition();

		entityAABBPosition = entityAABBPosition - tilemapPosition;

		Vec3::Vec3 tilemapScale = GetScale();

		float scaledTileWidth = tileWidth * tilemapScale.x;
		float scaledTileHeight = tileHeight * tilemapScale.y;

		int leftTile = static_cast<int>((entityAABBPosition.x - entityAABBExtents.x) / scaledTileWidth);
		int rightTile = static_cast<int>((entityAABBPosition.x + entityAABBExtents.x) / scaledTileWidth);
		int topTile = static_cast<int>((entityAABBPosition.y - entityAABBExtents.y) / scaledTileHeight);
		int bottomTile = static_cast<int>((entityAABBPosition.y + entityAABBExtents.y) / scaledTileHeight);

		if (leftTile < 0)
		{
			leftTile = 0;
		}

		if (rightTile >= static_cast<int>(gridWidth))
		{
			rightTile = gridWidth - 1;
		}

		if (topTile < 0)
		{
			topTile = 0;
		}

		if (bottomTile >= static_cast<int>(gridHeight))
		{
			bottomTile = gridHeight - 1;
		}

		for (int i = leftTile; i <= rightTile; i++)
		{
			for (int j = topTile; j <= bottomTile; j++)
			{
				for (int k = 0; k < tileGrid.size(); k++)
				{
					Tile::Tile* tile = tileGrid[k][j][i];

					if (tile != nullptr && !tileGrid[k][j][i]->GetIsWalkable())
					{
						return true;
					}
				}
			}
		}

		return false;
	}

	Tilemap::~Tilemap()
	{
		for (int i = 0; i < tileGrid.size(); i++)
		{
			for (unsigned int j = 0; j < gridHeight; j++)
			{
				delete[] tileGrid[i][j];
			}

			delete[] tileGrid[i];
		}
		tileGrid.clear();

		for (int i = 0; i < tiles.size(); i++)
		{
			delete tiles[i];
		}
		tiles.clear();
	}
}
