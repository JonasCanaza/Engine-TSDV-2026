#include "UVCoords/uv_frame.h"

namespace UVFrame
{
	UVFrame::UVFrame()
	{
		uvCoords[0].u = 0.0f;
		uvCoords[0].v = 0.0f;

		uvCoords[1].u = 1.0f;
		uvCoords[1].v = 0.0f;

		uvCoords[2].u = 1.0f;
		uvCoords[2].v = 1.0f;

		uvCoords[3].u = 0.0f;
		uvCoords[3].v = 1.0f;
	}

	UVFrame::UVFrame(float framePosX, float framePosY, float frameWidth, float frameHeight, float textWidth, float textHeight)
	{
		//Top left
		uvCoords[0].u = framePosX / textWidth;
		uvCoords[0].v = framePosY / textHeight;

		//Top right
		uvCoords[1].u = (framePosX + frameWidth) / textWidth;
		uvCoords[1].v = framePosY / textHeight;

		//Bottom right
		uvCoords[2].u = (framePosX + frameWidth) / textWidth;
		uvCoords[2].v = (framePosY + frameHeight) / textHeight;

		//Bottom left
		uvCoords[3].u = framePosX / textWidth;
		uvCoords[3].v = (framePosY + frameHeight) / textHeight;
	}

	UVFrame::~UVFrame()
	{

	}
}