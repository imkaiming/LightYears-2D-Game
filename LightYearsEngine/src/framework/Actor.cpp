#include "framework/Actor.h"
#include "framework/Level.h"
#include "framework/Core.h"
#include "framework/Utility.h"

namespace ly
{
	Actor::Actor(Level* mMasterLevel, shared<sf::Texture> texture):
		mMasterLevel{mMasterLevel},
		mBeginPlay{false},
		mTexture{texture},
		mSprite{*texture}
	{
		setTexture(mTexture);
	}



	Actor::Actor(Actor&& other) noexcept
		:mBeginPlay{other.mBeginPlay},
		mMasterLevel{other.mMasterLevel},
		mTexture{std::move(other.mTexture)},
		mSprite{std::move(other.mSprite)}
	{
		other.mMasterLevel = nullptr;
	}

	Actor::~Actor()
	{
		//LOG("actor destroyed");
		mMasterLevel = nullptr;
	}


	void Actor::beginPlayInternal()
	{
		if(!mBeginPlay)
		{
			mBeginPlay = true;
			beginPlay();
		}

	}

	void Actor::beginPlay()
	{
		//LOG("actor begin play");/
	}

	void Actor::tickInternal(float deltaTime)
	{
		if(IsPendingDestroy()) return;
		tick(deltaTime);
	}

	void Actor::tick(float deltaTime)
	{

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
		return rotationToVector(getActorRotation().asDegrees());
	}

	sf::Vector2f Actor::getActorRightDirection() const
	{
		return rotationToVector(getActorRotation().asDegrees() + 90.f);
	}

	void Actor::centerPivot()
	{
		mSprite.setOrigin(mSprite.getLocalBounds().getCenter());
	}

	sf::Vector2u Actor::getWindowSize() const
	{
		return mMasterLevel->getWindowSize();
	}

}