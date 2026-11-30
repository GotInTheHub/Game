#pragma once
#include "engine_system.h"

namespace Engine
{
	class IFixedUpdateSystem : public IEngineSystem
	{
	public:
		virtual void fixedUpdate(float fixedDt) = 0;
	};
}