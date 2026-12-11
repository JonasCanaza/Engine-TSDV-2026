#include "animation.h"

namespace Animation
{
	Animation::Animation()
	{

	}

	void Animation::AddFrame(float framePosX, float framePosY, float frameWidth, float frameHeight, float textWidth, float textHeight, float durationInSeconds, bool shouldLoop)
	{
		UVFrame::UVFrame frame = UVFrame::UVFrame(framePosX, framePosY, frameWidth, frameHeight, textWidth, textHeight);

		length = durationInSeconds;

		framesCount++;

		loops = shouldLoop;

		animationFrames.push_back(frame);
	}

	void Animation::Update(float deltaTime)
	{
		if (isRunning)
		{
			timer += deltaTime;

			if (timer >= length && !loops)
			{
				isRunning = false;
				currentFrameIndex = static_cast<int>(animationFrames.size()) - 1;
			}
			else
			{
				while (timer >= length)
				{
					timer -= length;
				}

				float frameLength = length / animationFrames.size();
				currentFrameIndex = static_cast<int>(timer / frameLength);

			}

			if (lastFrameIndex != currentFrameIndex)
			{
				currentFrame = &animationFrames[currentFrameIndex];
				lastFrameIndex = currentFrameIndex;
			}
		}
	}

	void Animation::Restart()
	{
		currentFrameIndex = 0;
		timer = 0;
	}

	void Animation::RunAnimation()
	{
		isRunning = true;
	}

	void Animation::SetFrameUV(int frameIndex, UVFrame::UVFrame newUV)
	{
		animationFrames[frameIndex] = newUV;
	}

	UVFrame::UVFrame* Animation::GetCurrentFrame()
	{
		return currentFrame;
	}

	int Animation::GetFramesCount()
	{
		return framesCount;
	}

	bool Animation::GetIsRunning()
	{
		return isRunning;
	}

	Animation::~Animation()
	{

	}
}