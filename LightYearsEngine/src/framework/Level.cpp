#include "framework/Level.h"
#include "framework/Actor.h"
#include "framework/Application.h"


namespace ly
{

	Level::Level(Application* mMasterApp):
		mMasterApp{mMasterApp},
		mBeginPlay{false},
		mActors{}, mPendingActors{}

	{
	}

	Level::~Level()
	{
	}

	void Level::beginPlay()
	{
	}


	void Level::beginPlayInternal()
	{
		if(!mBeginPlay)
		{
			mBeginPlay = true;
			beginPlay();
		}
	}


	void Level::processPendingActors()
	{
		if(mPendingActors.empty()) return;

		// we already know the maximum numbers of elements we are going to iterate
		// so we can pre allocate the total amount of memory we need for better performance
		mActors.reserve(mActors.size() + mPendingActors.size());

		// avoid copying each actors with a const reference
		for(auto& actor : mPendingActors)
		{
			actor->beginPlayInternal();
			mActors.emplace_back(std::move(actor));
		}

		mPendingActors.clear();

	}

	void Level::updateActors(float deltaTime)
	{
		for(size_t i = 0; i < mActors.size();)
		{
			const auto& actor = mActors[i];
			if(actor->IsPendingDestroy())
			{
				std::swap(mActors[i], mActors.back());
				mActors.pop_back();
			} else
			{
				actor->tick(deltaTime);
				++i;
			}
		}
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

	void Level::tickInternal(float deltaTime)
	{
		//LOG("level tick internal");

		processPendingActors();
		updateActors(deltaTime);
		tick(deltaTime);
	}


	// gameplay tick
	void Level::tick(float deltaTime)
	{
		//LOG("ticking at frame rate %.f", 1.f / deltaTime);

	}

	bool Level::isTextureExtensionFileValid(const std::string& filename) const
	{
		static const set<std::string> validExtensions = {"png", "jpg", "jpeg"};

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
		return mMasterApp->getWindowSize();
	}

	bool Level::isTexturePathValid(const std::string& texturePath) const
	{
		return !texturePath.empty() && std::filesystem::exists(texturePath) && isTextureExtensionFileValid(texturePath);
	}

	void Level::render(sf::RenderWindow& window)
	{
		for(auto& actor : mActors)
		{
			actor->render(window);
		}
	}

	void Level::printAll()
	{
		AssetManager::getInstance().printAll();
	}

}