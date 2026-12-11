#pragma once

#include <vector>

#include "UVCoords/uv_frame.h"
#include "Defines/dll_define.h"

namespace Animation
{
	class Animation
	{
	private:
		float length = 0.f;
		float timer = 0.f;
		int currentFrameIndex = 0;
		std::vector<UVFrame::UVFrame> animationFrames;

		UVFrame::UVFrame* currentFrame = nullptr;
		int lastFrameIndex = -1;

		int framesCount = 0;
		bool loops = false;
		bool isRunning = false;

	public:
		ENGINE_API Animation();

		void ENGINE_API AddFrame(float framePosX, float framePosY, float frameWidth, float frameHeight, float textWidth, float textHeight, float durationInSeconds, bool shouldLoop);

		void Update(float deltaTime);
		void Restart();
		void ENGINE_API RunAnimation();
		void ENGINE_API SetFrameUV(int frameIndex, UVFrame::UVFrame newUV);

		UVFrame::UVFrame* GetCurrentFrame();
		int GetFramesCount();
		bool ENGINE_API GetIsRunning();

		ENGINE_API ~Animation();
	};
}
