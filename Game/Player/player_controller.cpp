#include "player_controller.hpp"
#include <iostream>
#include <Engine/Debug/Logger/logger.h>
#include <Engine/Input/keyboard.hpp>

namespace Game
{
    void PlayerController::initialize(Engine::EngineContext& context)
    {
        m_context = &context;
    }

    void PlayerController::update(ActionMap<GameAction>& input, Engine::InputSystem& inputSystem)
    {
        float x = input.getAxis(GameAction::MoveRight, inputSystem);
        float z = input.getAxis(GameAction::MoveForward, inputSystem);


        if (x != 0.0f || z != 0.0f) {
            move(x, z);
        }

        if (input.isPressed(GameAction::Jump, inputSystem))
            jump();

        if (input.isPressed(GameAction::Shoot, inputSystem))
            shoot();
    }

    void PlayerController::jump()
    {
        if (m_context)
			m_context->get<Engine::Logger>().log(Engine::LogLevel::DEBUG, Engine::LogCategory::GAMEPLAY, "Player jumped!");
    }
    void PlayerController::move(float, float)
    {
		if (m_context)
			m_context->get<Engine::Logger>().log(Engine::LogLevel::DEBUG, Engine::LogCategory::GAMEPLAY, "Player moved!");
    }
    void PlayerController::shoot() {
        if (m_context)
			m_context->get<Engine::Logger>().log(Engine::LogLevel::DEBUG, Engine::LogCategory::GAMEPLAY, "Player shot!");
    }
}