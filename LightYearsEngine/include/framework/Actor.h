#pragma once

#include "framework/Object.h"
#include "framework/Core.h"
#include "framework/AssetManager.h"
#include "framework/Utility.h"

#include <SFML/Graphics.hpp>

namespace ly
{
	class Level;
	class Actor : public Object
	{
	public:
		//Actor(Level* mMasterLevel, const std::string& texturePath); // ="");
		Actor(Level* mMasterLevel, shared<sf::Texture> texture);
		Actor(Actor&& other) noexcept;
		~Actor();

		void setTexture(shared<sf::Texture> texture);
		void render(sf::RenderWindow& window);

		void beginPlayInternal();
		virtual void beginPlay();

		void tickInternal(float deltaTime);
		virtual void tick(float deltaTime);

		void setActorLocation(const sf::Vector2f& location);
		void setActorRotation(const sf::Angle rotation);
		void addActorLocationOffset(const sf::Vector2f& offset);
		void addActorRotationOffset(const sf::Angle offset);
		sf::Vector2f getActorLocation() const;
		sf::Angle getActorRotation() const ;
		sf::Vector2f getActorForwardDirection() const;
		sf::Vector2f getActorRightDirection() const;
		void centerPivot();

	private:
		Level* mMasterLevel;
		bool mBeginPlay;
		
		//std::string texturePath;
		shared<sf::Texture> mTexture; // we dont want to load the texture multiple times for each actors
		sf::Sprite mSprite;
	};
}