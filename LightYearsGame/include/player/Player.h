#pragma once
#include "spaceship/Spaceship.h"
#include "interface/IWeaponHandler.h"
#include "framework/Core.h"

namespace ly
{
	class Weapon;
	class IShootable;
	class Player: public Spaceship, public IWeaponHandler
	{
	public:
		Player(weak<Level> level);
		~Player() override;

		void tick(float deltaTime) override;

		// IWeaponHandler
		void fireWeapon() override;
		void equipWeapon(weak<Weapon> weapon) override;
		void initWeapon();
		weak<Weapon> getWeapon() const override;


		// IMOVABLE
		void updatePosition() override;
		void updateRotation() override;

		// getter
		sf::Vector2f getWeaponOffsetPosition() const { return mWeaponOffsetPosition; }
		void setWeaponOffsetPosition(sf::Vector2f newPosition) { mWeaponOffsetPosition = newPosition; }
		sf::Vector2f getWeaponOffsetRotation() const { return mWeaponOffsetRotation; }
		void setWeaponOffsetRotation(sf::Vector2f newRotation)
		{
			normalizeVector(newRotation);
			mWeaponOffsetRotation = newRotation;
		}
		//inline static const std::string defaultTexureKey = AssetKey::Texture::PLAYER;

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

		weak<Weapon> mWeapon;
		sf::Vector2f mMoveInput, mWeaponOffsetRotation, mWeaponOffsetPosition;

	};
}