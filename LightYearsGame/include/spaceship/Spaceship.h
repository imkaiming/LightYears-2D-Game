#pragma once
#include "framework/Actor.h"
#include "gameplay/Health.h"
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

	private:
		//inline static const std::string defaultTexureKey = AssetKey::Texture::PLAYER;

	protected:
		virtual void onHealthChanged(float amount, float health, float maxHealth);
		virtual void onDamageTaken(float amount, float health, float maxHealth);
		virtual void explode();

		sf::Vector2f mVelocity;
		float mSpeed;
		Health mHealth;
		weak<Object> selfReference;


		/*const char* defaultTextureKey = AssetKey::Texture::PLAYER;*/

		//const char* getDefaultTextureKey() const override
		//{
		//	return AssetKey::Texture::PLAYER;
		//}


	};
}