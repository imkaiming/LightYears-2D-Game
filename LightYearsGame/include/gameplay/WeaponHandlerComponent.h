#pragma once


#include "framework/Core.h"
#include "framework/Actor.h"
#include "framework/Delegate.h"

namespace ly
{
	class Weapon;
	struct WeaponConfig;
	class WeaponHandlerComponent
	{
	public:
		explicit WeaponHandlerComponent(Actor& owner);
		~WeaponHandlerComponent();

		sf::Vector2f getWeaponOffsetPosition() const { return mWeaponOffsetPosition; }
		sf::Angle getWeaponOffsetRotation() const { return mWeaponOffsetRotation; }

		void update(sf::Vector2f location, sf::Angle rotation);

		void fireWeapon();
		void equipWeapon(shared<Weapon> weapon);
		void initWeapon(const WeaponConfig& config);

		weak<Weapon> getWeapon() const;

		bool isActive() const;

	private:

		void setOffset(sf::Vector2f localPos, sf::Angle localRot); // place the weapon in the right direction

		Delegate<weak<Weapon>> onEquipped; // play sound
		Delegate<> onFired;

		weak<Weapon> mWeapon;
		Actor& mOwner;

		float mWeaponDistanceFromCenter;
		sf::Vector2f mWeaponOffsetPosition;
		sf::Angle mWeaponOffsetRotation;
	};
}