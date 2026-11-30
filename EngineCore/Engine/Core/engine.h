#pragma once

#include <memory>
#include <vector>

#include "../Window/window.h"
#include "../Input/input_system.hpp"
#include "../Debug/Console/console.h"
#include "../Debug/Logger/logger.h"
#include "../Graphics/renderer.h"
#include "../Physics/physics_system.h"
#include "engine_context.h"
#include "engine_config.h"
#include "engine_system.h"
#include "engine_system_fixed.h"

namespace Engine
{
    class Engine
    {
    public:
		Engine();
		~Engine();

		bool initialize(const EngineConfig& config);
		void requestQuit();
		void shutdown();

		void update(float dt);
        void beginFrame();
        void endFrame();

        bool isRunning() const;

        Window& window();
		InputSystem& input();
		Logger& logger();
		Console& console();
		Renderer& renderer();

		EngineContext& context();

    private:
		std::unique_ptr<Window> m_window;

		Logger m_logger;
		InputSystem m_input;
		Console m_console;
		PhysicsSystem m_physics;
		Renderer m_renderer;

		EngineContext m_context;

		// Drives initialize/update/shutdown uniformly. Order here is execution
		// order; shutdown unwinds only successfully initialized systems.
		std::vector<IEngineSystem*> m_systems;
		std::vector<IFixedUpdateSystem*> m_fixedUpdateSystems;
		size_t m_initializedSystemCount = 0;
		float m_fixedTimeStep = 1.0f / 60.0f;
		float m_fixedAccumulator = 0.0f;
		unsigned int m_maxFixedStepsPerFrame = 5;
		bool m_initialized = false;
    };
}