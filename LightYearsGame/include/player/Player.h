#pragma once
#include "spaceship/Spaceship.h"

namespace ly
{
	class Player final : public Spaceship
	{
	public:
		Player(weak<Level> level);
		~Player() override = default;

		void tick(float deltaTime) override;

		// IMOVABLE
		void update() override;

		void initWeapon();

	private:

		// HANDLE PLAYER INPUTS
		void handleInput();
		void resetInputValue();
		void clampInputOnEdge();

		// Utilities
		bool isPressingInputKeyUp();
		bool isPressingInputKeyLeft();
		bool isPressingInputKeyRight();
		bool isPressingInputKeyDown();
		bool isPressingInputKeyFire();
		bool isPressingInputKeyRotateRight();
		bool isPressingInputKeyRotateLeft();

		sf::Vector2f mMoveInput;
	};
}