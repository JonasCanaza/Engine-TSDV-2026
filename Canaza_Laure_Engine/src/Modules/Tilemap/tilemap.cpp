#include "Modules/Tilemap/tilemap.h"

#include <iostream>

#include "Tinyxml2/tinyxml2.h"

#include "Exceptions/exceptions.h"

namespace Tilemap
{
	Tilemap::Tilemap(glm::mat4 globalTRS, glm::vec4 color, Renderer::Renderer* renderer, const std::vector<float>& vertices, const std::vector<unsigned int>& indexes, const char* vertexShaderSource, const char* fragmentShaderSource) : Entity2D::Entity2D(globalTRS, color, renderer, vertices, indexes, material)
	{
		fragmentShaderSource;
		vertexShaderSource;
	}

	Tile::Tile* Tilemap::GetTile(unsigned int id)
	{
		if (id > 0 && id < tiles.size() && tiles.size() > 0)
		{
			return &tiles[id];
		}

		return nullptr;
	}

	void Tilemap::SetTileInGrid(unsigned int layer, unsigned int col, unsigned int row, unsigned int id)
	{
		tileGrid[layer][col][row] = *GetTile(id);
	}

	void Tilemap::AddTile(Tile::Tile tile)
	{
		tiles.push_back(tile);
	}

	void Tilemap::Draw()
	{
		for (int i = 0; i < tileGrid.size(); i++)
		{
			for (unsigned int y = 0; y < gridHeight; y++)
			{
				for (unsigned int x = 0; x < gridWidth; x++)
				{
					tileGrid[i][y][x].Draw();
				}
			}
		}
	}

	void Tilemap::ImportTilemap(std::string tilemapXML, unsigned char* newTexturePath)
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

			rows;

			textureWidth = tilesetNode->FirstChildElement("image")->IntAttribute("width");
			textureHeight = tilesetNode->FirstChildElement("image")->IntAttribute("height");

			texture = renderer->CreateTexture(textureWidth, textureHeight, ColorFormat::ColorFormat::RGBA, newTexturePath);

			texturePath = newTexturePath;


		}
		catch (Exceptions::ImportTilemapFailed data)
		{
			std::cout << data.What();
		}
	}

	Tilemap::~Tilemap()
	{

	}
}
