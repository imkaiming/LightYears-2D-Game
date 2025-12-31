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
		~Player() override = default;

		void tick(float deltaTime) override;
		void render(sf::RenderWindow& window) override;

		// IWeaponHandler
		void fireWeapon() override;
		void equipWeapon(weak<Weapon> weapon) override;
		void initWeapon();
		weak<Weapon> getWeapon() const override;

		// IMOVABLE
		void move() override;

	private:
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

		sf::Vector2f mMoveInput;
		weak<Weapon> mWeapon;
		sf::Vector2f mRelativeWeaponPostion;

		//const char* defaultTextureKey = AssetKey::Texture::PLAYER;
		//const char* getDefaultTextureKey() const override
		//{
		//	return AssetKey::Texture::PLAYER;
		//}
	};
}