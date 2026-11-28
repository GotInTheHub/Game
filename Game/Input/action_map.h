#pragma once

#include <array>
#include <utility>
#include <Engine/Input/input_system.hpp>
#include "game_action.hpp"

namespace Game
{
	struct Binding
	{
		Engine::Key key = Engine::Key::Unknown;
		Engine::MouseButton mouseButton = Engine::MouseButton::Count;
		Engine::Key positive = Engine::Key::Unknown;
		Engine::Key negative = Engine::Key::Unknown;
		bool hasKey() const { return key != Engine::Key::Unknown; }
		bool hasMouseButton() const { return mouseButton != Engine::MouseButton::Count; }
		bool hasAxis() const { return positive != Engine::Key::Unknown || negative != Engine::Key::Unknown; }
	};

	template<typename TAction>
	class ActionMap
	{
	public:
		bool bind(TAction action, Engine::Key key)
		{
			if (key == Engine::Key::Unknown)
				return false;

			m_bindings[static_cast<size_t>(action)].key = key;

			return true;
		}

		bool bind(TAction action, Engine::MouseButton button)
		{
			if (button == Engine::MouseButton::Count)
				return false;

			m_bindings[static_cast<size_t>(action)].mouseButton = button;
			return true;
		}

		bool bindAxis(TAction action, Engine::Key positive, Engine::Key negative)
		{
			if (positive == Engine::Key::Unknown || negative == Engine::Key::Unknown)
				return false;

			m_bindings[static_cast<size_t>(action)].positive = positive;
			m_bindings[static_cast<size_t>(action)].negative = negative;

			return true;
		}

		bool isPressed(TAction action, Engine::InputSystem& input) const
		{
			const Binding& binding = m_bindings[static_cast<size_t>(action)];
			return (binding.hasKey() && input.keyboard().isPressed(binding.key)) ||
				(binding.hasMouseButton() && input.mouse().isPressed(binding.mouseButton));
		}

		bool isDown(TAction action, Engine::InputSystem& input) const
		{
			const Binding& binding = m_bindings[static_cast<size_t>(action)];
			return (binding.hasKey() && input.keyboard().isDown(binding.key)) ||
				(binding.hasMouseButton() && input.mouse().isDown(binding.mouseButton));
		}

		float getAxis(TAction action, Engine::InputSystem& input) const
		{
			if (!m_bindings[static_cast<size_t>(action)].hasAxis())
				return 0.0f;

			const Engine::Key pos = m_bindings[static_cast<size_t>(action)].positive;
			const Engine::Key neg = m_bindings[static_cast<size_t>(action)].negative;

			float value = 0.0f;

			if (input.keyboard().isDown(pos))
				value += 1.0f;

			if (input.keyboard().isDown(neg))
				value -= 1.0f;

			return value;
		}

	private:
		std::array<Binding, static_cast<size_t>(TAction::Count)> m_bindings;
	};
}