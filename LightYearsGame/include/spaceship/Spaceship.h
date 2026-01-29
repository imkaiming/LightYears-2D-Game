#pragma once
#include "framework/Actor.h"
#include "gameplay/HealthComponent.h"
#include "interface/IMovable.h"
#include "factory/WeaponConfig.h"

/* Spaceship class is responsible of the moving part of the actor */
namespace ly
{
	class Weapon;
	class WeaponHandlerComponent;
	class Spaceship: public Actor, public IMovable
	{
	public:
		Spaceship(weak<Level>  level, float speed);
		Spaceship(weak<Level>  level, const char* textureKey, float speed);
		~Spaceship() override;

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

	protected:

		// Weapon Handler Connection
		//WeaponHandlerComponent* getWeaponHandler() const ;
		void fireWeapon();
		void equipWeapon(shared<Weapon> weapon);
		void initWeapon(const WeaponConfig& config);

		virtual void onHealthChanged(float amount, float health, float maxHealth);
		virtual void onDamageTaken(float amount, float health, float maxHealth);
		virtual void explode();

		void blink();
		void updateBlink(float deltaTime);

		float mBlinkDuration, mBlinkTime, mSpeed;

		sf::Vector2f mVelocity;
		HealthComponent mHealth;

	private:
		unique<WeaponHandlerComponent> mWeaponHandler;

		//inline static const std::string defaultTexureKey = AssetKey::Texture::PLAYER;

	};
}