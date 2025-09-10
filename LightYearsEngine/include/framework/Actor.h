#pragma once

#include "framework/Object.h"
#include "framework/AssetCache.h"
#include "framework/AssetConfig.h"
#include "framework/PhysicSystem.h"
//#include <SFML/Graphics.hpp>

class b2World;
class b2Body;

namespace ly
{
	// forcing the global scope for these types
	//using ::b2BodyId;
	//using ::b2BodyDef;
	//using ::b2WorldId;

	class Level;
	//class b2BodyId;
	class Actor : public Object
	{
	public:
		//Actor(Level* mMasterLevel, const std::string& texturePath); // ="");
		Actor(Level* level, shared<sf::Texture> texture);
		Actor(Actor&& other) noexcept;
		virtual ~Actor() ;

		virtual void render(sf::RenderWindow& window);
		virtual void tick(float deltaTime);

		void setTexture(shared<sf::Texture> texture);
		virtual void beginPlay();

		//void beginPlayInternal();
		//void tickInternal(float deltaTime);

		void setActorLocation(const sf::Vector2f& location);
		void setActorRotation(const sf::Angle rotation);
		void addActorLocationOffset(const sf::Vector2f& offset);
		void addActorRotationOffset(const sf::Angle offset);

		sf::Vector2f getActorLocation() const;
		sf::Angle getActorRotation() const ;
		sf::Vector2f getActorForwardDirection() const;
		sf::Vector2f getActorRightDirection() const;
		sf::FloatRect getGlobalBounds() const;

		void centerPivot();

		sf::Vector2u getWindowSize() const;
		Level* getLevel() const;
		sf::Sprite& getSprite();

		bool isOutOfWindowBounds() const; 

		void setEnablePhysic(bool enable);
		virtual void onActorBeginOverlap(Actor* actor);
		virtual void onActorEndOverlap(Actor* actor);

		void toDestroy() override;
	private:
		void updatePhysicBodyTransform();
		Level* mLevel;
		bool mBeginPlay;
		//std::string texturePath;
		shared<sf::Texture> mTexture; // we dont want to load the texture multiple times for each actors
		sf::Sprite mSprite;

		bool mPhysicEnable;
		b2BodyId mPhysicBody;
	};
}