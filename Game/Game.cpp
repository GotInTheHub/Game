#include "game.hpp"

namespace Game
{
    void Game::initialize(Engine::Engine& engine)
    {
		m_player.initialize(engine.context());

        m_controls.bind(GameAction::Jump, Engine::Key::Space);
        m_controls.bind(GameAction::Shoot, Engine::MouseButton::Left);
        m_controls.bind(GameAction::Exit, Engine::Key::Escape);

        m_controls.bindAxis(GameAction::MoveForward,
            Engine::Key::W,
            Engine::Key::S);

        m_controls.bindAxis(GameAction::MoveRight,
            Engine::Key::D,
            Engine::Key::A);
    }

    void Game::update(Engine::Engine& engine)
    {
		Engine::InputSystem& input = engine.input();

		m_player.update(m_controls, input);

		if (m_controls.isPressed(GameAction::Exit, input))
		{
			engine.shutdown();
		}
    }

    void Game::render(Engine::Engine&)
    {}

    void Game::shutdown()
    {
    }
}