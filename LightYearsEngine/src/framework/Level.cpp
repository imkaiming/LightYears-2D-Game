#include "framework/Level.h"
#include "framework/Actor.h"
#include "framework/Application.h"
#include "framework/AssetKey.h"
#include "framework/AssetCache.h"

namespace ly
{

	Level::Level(Application* app):
		mApp{app},
		mBeginPlay{false},
		mActors{}, mPendingActors{}

	{
	}

	Level::~Level()
	{
	}

	void Level::beginPlay()
	{
		if(!mBeginPlay)
		{
			mBeginPlay = true;
			//beginPlayInternal();
		}
	}

	//void Level::beginPlayInternal()
	//{
	//}

	// bring the newcomers into the main list
	void Level::processPendingActors()
	{
		if(mPendingActors.empty()) return;

		// we already know the maximum numbers of elements we are going to iterate
		// so we can pre allocate the total amount of memory we need for better performance
		size_t oldSize = mActors.size();
		mActors.reserve(mActors.size() + mPendingActors.size());
		mActors.insert(mActors.end(),
					   std::make_move_iterator(mPendingActors.begin()),
					   std::make_move_iterator(mPendingActors.end()));

		// avoid copying each actors with a const reference
		for(size_t i = oldSize; i < mActors.size(); ++i)
		{
			mActors[i]->beginPlay();
			//mActors.emplace_back(std::move(pending));
		}

		mPendingActors.clear();
	}

	void Level::updateActors(float deltaTime)
	{
		// std::remove_if combines all the deletion into a single pass O(N)
		mActors.erase(std::remove_if(
			mActors.begin(), mActors.end(),
			[](const shared<Actor>& actor) { return actor->isPendingDestroy(); }),
			mActors.end());

		for(const auto& actor : mActors)
		{
			actor->tick(deltaTime);
		}

		/*
		for(size_t i = 0; i < mActors.size();)
		{
			const shared<Actor>& actor = mActors[i];
			if(actor->IsPendingDestroy())
			{
				std::swap(mActors[i], mActors.back());
				mActors.pop_back();
			} else
			{
				actor->tick(deltaTime);
				++i;
			}
		}*/
		/*
		for(std::_Vector_iterator iterator = mActors.begin(); iterator != mActors.end();)
		{
			const shared<Actor>& actor = *iterator; // local reference

			if(actor->IsPendingDestroy())
			{
				iterator = mActors.erase(iterator);
			} else
			{
				actor->tick(deltaTime);
				++iterator;
			}
		}*/
	}

	void Level::tick(float deltaTime)
	{
		if(!mBeginPlay) beginPlay();

		processPendingActors();
		updateActors(deltaTime);
		//tickInternal(deltaTime);
		//LOG("mActors.size = %d", (int) mActors.size());
	}


	// gameplay tick
	//void Level::tickInternal(float deltaTime)
	//{
	//	//LOG("ticking at frame rate %.f", 1.f / deltaTime);
	//}

	bool Level::isTextureExtensionFileValid(const std::string& filename) const
	{
		static const Set<std::string> validExtensions = {"png", "jpg", "jpeg"};

		std::filesystem::path filepath(filename);
		std::string extension = filepath.extension().string();

		if(!extension.empty() && extension[0] == '.')
		{
			extension = extension.substr(1);
		}

		std::transform(extension.begin(), extension.end(), extension.begin(),
					   [](char c) { return std::tolower(c); });

		if(validExtensions.count(extension))
		{
			return true;
		} else
		{
			throw std::runtime_error("Texture File has wrong extension type : " + extension);
			return false;
		}


		//size_t pos = filename.rfind('.');
		//if(pos == std::string::npos)
		//{
		//	return false;
		//}
		//std::string extension = filename.substr(pos + 1);

		//for(size_t i = 0; i < extension.size(); i++)
		//{
		//	extension[i] = tolower(extension[i]);
		//}

		//if(!extension.compare("jpg") || !extension.compare("png"))
		//	return true;
		//else
		//{
		//	std::cerr << "Texture File has wrong extension type : " << extension << std::endl;
		//	return false;
		//}
	}

	sf::Vector2u Level::getWindowSize() const
	{
		return mApp->getWindowSize();
	}

	bool Level::isTexturePathValid(const std::string& texturePath) const
	{
		return !texturePath.empty() && std::filesystem::exists(texturePath) && isTextureExtensionFileValid(texturePath);
	}

	void Level::render(sf::RenderWindow& window)
	{
		std::for_each(mActors.rbegin(), mActors.rend(), [&window](const shared<Actor>& actor) { actor->render(window); });
		//for(const shared<Actor>& actor : mActors)
		//{
		//	actor->render(window);
		//}
	}

	weak<Level> Level::getWeakFromThis()
	{
		return shared_from_this();
	}

	void Level::printAll()
	{
		AssetCache::getInstance().printAll();
	}

	Application* Level::getApplication() const
	{
		return mApp;
	}

	//void Level::test()
	//{
	//	const std::string texturePath = AssetConfig::getInstance().getResource(AssetKey::Texture::BLUELASER);
	//	static sf::Sprite test{*(AssetCache::getInstance().loadTexture(texturePath)).get()};
	//	shared<Actor> actor = std::make_shared<Actor>(this, AssetCache::getInstance().loadTexture(texturePath));
	//	actor.get()->setActorLocation({400, 400});
	//	actor.get()->getSprite().setColor(sf::Color::Red);
	//	mActors.emplace_back(actor);
	//}
}