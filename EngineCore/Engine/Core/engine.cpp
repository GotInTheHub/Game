#include "engine.h"

namespace Engine
{
	Engine::Engine()
	{ }

	Engine::~Engine()
	{
		shutdown();
	}

	bool Engine::initialize(const EngineConfig& config)
	{
		if (m_window)
			return false;

		m_window = std::make_unique<Window>(
			config.width,
			config.height,
			config.title.c_str()
		);

		m_window->setInputSystem(&m_input);

        // Register every system once, up front. From here on, adding a new
        // system is: add the member, add one provide<>() line, add it to
        // m_systems - nothing else in this function changes.
		m_context.provide<Window>(m_window.get());
		m_context.provide<InputSystem>(&m_input);
		m_context.provide<Logger>(&m_logger);
		m_context.provide<Console>(&m_console);
		m_context.provide<Renderer>(&m_renderer);

#ifdef _DEBUG
		m_logger.setMinLogLevel(LogLevel::DEBUG);
#endif

        m_systems = { &m_logger, &m_console, &m_renderer };

		for (IEngineSystem* system : m_systems)
		{
			if (!system->initialize(m_context))
			{
				system->shutdown();
				shutdown();
				return false;
			}
			++m_initializedSystemCount;
		}

		m_initialized = true;
		return true;
	}

	void Engine::update(float dt)
	{
		if (!m_initialized)
			return;

		for (IEngineSystem* system : m_systems)
		{
			system->update(dt);
		}
    }

	void Engine::requestQuit()
	{
		if (m_window)
			m_window->close();
	}

	void Engine::beginFrame()
	{
		if (!m_initialized)
			return;

		m_input.beginFrame();
		m_window->pollEvents();
	}

	void Engine::endFrame()
	{
		if (!m_initialized)
			return;

		m_renderer.endFrame();
	}

	bool Engine::isRunning() const
	{
		return m_initialized && m_window && !m_window->shouldClose();
	}

	void Engine::shutdown()
	{
		while (m_initializedSystemCount > 0)
		{
			m_systems[--m_initializedSystemCount]->shutdown();
		}

		m_initialized = false;
		if (m_window)
			m_window->close();
	}

    Window& Engine::window()
    {
		if (!m_window)
			throw std::runtime_error("Engine window not initialized");

        return *m_window;
    }

    InputSystem& Engine::input()
    {
        return m_input;
    }
    Logger& Engine::logger()
    {
        return m_logger;
    }
    Console& Engine::console()
    {
		return m_console;
    }
    Renderer& Engine::renderer()
    {
		return m_renderer;
    }
    EngineContext& Engine::context()
    {
		return m_context;
    }
}