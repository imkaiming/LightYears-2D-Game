#pragma once
#include "framework/Actor.h"
#include "framework/Utility.h"
#include "gameplay/HealthComponent.h"
#include "gameplay/WeaponHandlerComponent.h"
#include "interface/IMovable.h"

/* Spaceship class is responsible of the moving part of the actor */
namespace ly
{
	class Spaceship: public Actor, public IMovable
	{
	public:
		Spaceship(weak<Level>  level, float speed);
		Spaceship(weak<Level>  level, const char* textureKey, float speed);
		~Spaceship() override = default;

		// Actor
		void tick(float deltaTime) override;
		void beginPlay() override;
		void damageTaken(float amount) override;

		// IMOVABLE
		void update() override;
		void setSpeed(const float speed) override;
		float getSpeed() const override;
		void setVelocity(const sf::Vector2f velocity) override;
		sf::Vector2f getVelocity() const override;


		// Weapon Handler Connection
		void fireWeapon();
		void initWeapon(); // template later

	protected:
		virtual void onHealthChanged(float amount, float health, float maxHealth);
		virtual void onDamageTaken(float amount, float health, float maxHealth);
		virtual void explode();

		void blink();
		void updateBlink(float deltaTime);

		float mBlinkDuration, mBlinkTime, mSpeed;

		sf::Vector2f mVelocity;
		HealthComponent mHealth;
		WeaponHandlerComponent mWeaponHandler;

	private:

		//inline static const std::string defaultTexureKey = AssetKey::Texture::PLAYER;

	};
}