#pragma once
#include "../Core/engine_system_fixed.h"

namespace Engine
{
	class PhysicsSystem : public IFixedUpdateSystem
	{
	private:
		bool m_initialized = false;

	public:
		PhysicsSystem() = default;
		~PhysicsSystem() override;

		bool initialize(EngineContext& context) override;
		void shutdown() override;
		void update(float dt) override;
		void fixedUpdate(float fixedDt) override;

		bool isInitialized() const { return m_initialized; }
	};
}