#include "framework/Actor.h"
#include "framework/Level.h"
#include "framework/Core.h"
#include "framework/Utility.h"

namespace ly
{
	Actor::Actor(Level* level, shared<sf::Texture> texture):
		mLevel{level},
		mTexture{texture},
		mBeginPlay{false},
		mSprite{*texture}
	{
		setTexture(mTexture);
	}

	Actor::Actor(Actor&& other) noexcept
		:mBeginPlay{other.mBeginPlay},
		mLevel{other.mLevel},
		mTexture{std::move(other.mTexture)},
		mSprite{std::move(other.mSprite)}
	{
		other.mLevel = nullptr;
	}

	Actor::~Actor()
	{
		mLevel = nullptr;
	}

	//void Actor::beginPlayInternal()
	//{
	//}

	void Actor::beginPlay()
	{
		if(!mBeginPlay)
		{
			mBeginPlay = true;
			//beginPlayInternal();
		}

		//LOG("actor begin play");/
	}

	//void Actor::tickInternal(float deltaTime)
	//{
	//	tick(deltaTime);
	//}
	void Actor::tick(float deltaTime)
	{
		if(IsPendingDestroy()) return;
		//LOG("actor tick");
	}


	void Actor::render(sf::RenderWindow& window)
	{
		if(IsPendingDestroy()) return;
		window.draw(mSprite);
	}

	void Actor::setTexture(shared<sf::Texture> texture)
	{
		mSprite.setTexture(*mTexture);

		int textureWidth = mTexture->getSize().x;
		int textureHeight = mTexture->getSize().y;
		mSprite.setTextureRect(sf::IntRect(sf::Vector2i{0,0}, sf::Vector2i{textureWidth,textureHeight}));
		centerPivot();
	}

	void Actor::setActorLocation(const sf::Vector2f& location)
	{
		mSprite.setPosition(location);
	}

	void Actor::setActorRotation(const sf::Angle rotation)
	{
		mSprite.setRotation(rotation);
	}

	void Actor::addActorLocationOffset(const sf::Vector2f& offset)
	{
		setActorLocation(getActorLocation() + offset);
	}

	void Actor::addActorRotationOffset(const sf::Angle offset)
	{
		setActorRotation(getActorRotation() + offset);
	}

	sf::Vector2f Actor::getActorLocation()const
	{
		return mSprite.getPosition();
	}

	sf::Angle Actor::getActorRotation() const
	{
		return mSprite.getRotation();
	}

	sf::Vector2f Actor::getActorForwardDirection() const
	{
		return rotationToVector(getActorRotation().asDegrees() - 90);
	}

	sf::Vector2f Actor::getActorRightDirection() const
	{
		return rotationToVector(getActorRotation().asDegrees());
	}

	void Actor::centerPivot()
	{
		mSprite.setOrigin(mSprite.getLocalBounds().getCenter());
	}

	sf::Vector2u Actor::getWindowSize() const
	{
		return mLevel->getWindowSize();
	}

	Level* Actor::getLevel() const
	{
		return mLevel;
	}

	sf::FloatRect Actor::getGlobalBounds() const
	{
		return mSprite.getGlobalBounds();
	}

	bool Actor::isOutOfWindowBounds() const
	{
		float windowWidth = mLevel->getWindowSize().x;
		float windowHeight = mLevel->getWindowSize().y;

		float actorWidth = mSprite.getGlobalBounds().size.x;
		float actorHeight = mSprite.getGlobalBounds().size.y;

		float posX = getActorLocation().x;
		float posY = getActorLocation().y;

		//LOG("posX = %.f", posX);
		//LOG("posY = %.f", posY);

		if(posX < - actorWidth || posX > windowWidth + actorWidth)
			return true;

		if(posY < - actorHeight || posY > windowHeight + actorHeight)
			return true;
		return false;
	}

	sf::Sprite& Actor::getSprite()
	{
		return mSprite;
	}
}