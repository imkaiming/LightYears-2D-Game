#include "framework/Level.h"
#include "framework/Actor.h"
#include "framework/Application.h"
#include "framework/Core.h"

#include <SFML/Graphics.hpp>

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
		//LOG("beginPlay");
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
				actor->tickInternal(deltaTime);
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

	void Level::render(sf::RenderWindow& window)
	{
		for(auto& actor : mActors)
		{
			actor->render(window);
		}
	}

}