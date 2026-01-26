#pragma once

#include "weapon/Weapon.h"
#include "framework/Delegate.h"
#include "framework/Utility.h"
#include <SFML/Graphics/RenderWindow.hpp>

namespace ly
{
	class Spaceship;
	class WeaponHandlerComponent
	{
	public:
		explicit WeaponHandlerComponent(Spaceship& owner);
		~WeaponHandlerComponent();

		sf::Vector2f getWeaponOffsetPosition() const { return mWeaponOffsetPosition; }
		//void setWeaponOffsetPosition(sf::Vector2f newPosition) { mWeaponOffsetPosition = newPosition; }
		sf::Angle getWeaponOffsetRotation() const { return mWeaponOffsetRotation; }
		//void setWeaponOffsetRotation(sf::Angle newRotation) { mWeaponOffsetRotation = newRotation; }


		//void tick(float deltaTime);
		//void render(sf::RenderWindow& window);
		void update(sf::Vector2f location, sf::Angle rotation);

		void fireWeapon();
		void equipWeapon(weak<Weapon> weapon);
		void initWeapon();

		weak<Weapon> getWeapon() const;

		bool isActive() const;

	private:

		void setOffset(sf::Vector2f localPos, sf::Angle localRot); // place the weapon in the right direction

		Delegate<weak<Weapon>> onEquipped; // play sound
		Delegate<> onFired;

		weak<Weapon> mWeapon;
		Spaceship& mOwner;

		float mWeaponDistanceFromCenter;
		sf::Vector2f mWeaponOffsetPosition;
		sf::Angle mWeaponOffsetRotation;
	};
}