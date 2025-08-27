#include "framework/Actor.h"
#include "framework/Core.h"

namespace ly
{
	//Actor::Actor(Level* mMasterLevel, const std::string& texturePath):
	//	mMasterLevel{mMasterLevel},
	//	mBeginPlay{false}, texturePath{texturePath}, 
	//	mTexture{AssetManager::getInstance().loadTexture(texturePath)},
	//	mSprite{*mTexture}
	//{
	//	mSprite.setTexture(*mTexture);
	//}

	Actor::Actor(Level* mMasterLevel, shared<sf::Texture> texture):
		mMasterLevel{mMasterLevel},
		mBeginPlay{false}, //texturePath{texturePath}, 
		mTexture{texture},
		mSprite{*texture}
	{
		mSprite.setTexture(*mTexture);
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
	}

}