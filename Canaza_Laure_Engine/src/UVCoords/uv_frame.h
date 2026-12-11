#pragma once

#include "UVCoords/uv_coords.h"
#include "Defines/dll_define.h"

namespace UVFrame
{
	class ENGINE_API UVFrame
	{
	private:
		const static int quadVerticesAmount = 4;

	public:
		UVCoords uvCoords[quadVerticesAmount] = {};

		UVFrame();
		UVFrame(float framePosX, float framePosY, float frameWidth, float frameHeight, float textWidth, float textHeight);
		~UVFrame();
	};
}