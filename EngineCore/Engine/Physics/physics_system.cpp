#include "physics_system.h"

namespace Engine
{
	Engine::PhysicsSystem::~PhysicsSystem()
	{
		shutdown();
	}

	bool Engine::PhysicsSystem::initialize(EngineContext&)
	{
		m_initialized = true;
		return true;
	}

	void Engine::PhysicsSystem::shutdown()
	{
		m_initialized = false;
	}

	void Engine::PhysicsSystem::update(float)
	{
	}

	void Engine::PhysicsSystem::fixedUpdate(float fixedDt)
	{
		if (!m_initialized || fixedDt <= 0.0f)
			return;

		// Advance physics state by exactly one fixed timestep here.
	}
}