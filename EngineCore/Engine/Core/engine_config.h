#pragma once
#include <string>

namespace Engine {
	struct EngineConfig
	{
		int width = 1280;
		int height = 720;
		std::string title = "Engine";
		float fixedTimeStep = 1.0f / 60.0f;
		unsigned int maxFixedStepsPerFrame = 5;
	};
}