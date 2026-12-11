#pragma once

#include "UVCoords/uv_coords.h"
#include "Defines/dll_define.h"

namespace UVFrame
{
	class ENGINE_API UVFrame
	{
		const static int quadVerticesAmount = 4;

		UVCoords uvCoords[quadVerticesAmount] = {};
	};
}