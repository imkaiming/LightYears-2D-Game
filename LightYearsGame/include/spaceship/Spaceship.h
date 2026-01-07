#pragma once
#include "framework/Actor.h"
#include "framework/Utility.h"
#include "gameplay/HealthComponent.h"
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
		void tick(float deltaTime) override;
		void render(sf::RenderWindow& window) override;
		//virtual void shoot() = 0;

		// IMOVABLE
		void move() override;
		void setSpeed(const float speed) override;
		float getSpeed() const override;
		void setVelocity(const sf::Vector2f velocity) override;
		sf::Vector2f getVelocity() const override;

		void damageTaken(float amount) override;
		void beginPlay() override;


	protected:
		virtual void onHealthChanged(float amount, float health, float maxHealth);
		virtual void onDamageTaken(float amount, float health, float maxHealth);
		virtual void explode();

		sf::Vector2f mVelocity;
		float mSpeed;
		HealthComponent mHealth;
		weak<Object> selfReference;

		float mBlinkDuration, mBlinkTime;
		//sf::Color mBlinkColorOffset;

		void blink();
		void updateBlink(float deltaTime);
	private:

		//inline static const std::string defaultTexureKey = AssetKey::Texture::PLAYER;

	};
}