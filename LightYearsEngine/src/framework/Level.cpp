#include "framework/Level.h"
#include "framework/Actor.h"
#include "framework/Application.h"
#include "framework/Core.h"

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

	// gameplay tick
	void Level::tick(float deltaTime)
	{
		//LOG("ticking at frame rate %.f", 1.f / deltaTime);

	}

	void Level::tickInternal(float deltaTime)
	{
		for(shared<Actor> actor : mPendingActors)
		{
			mActors.push_back(actor);
			actor->beginPlayInternal();
		}

		mPendingActors.clear();

		for(shared<Actor> actor : mActors)
		{
			actor->tick(deltaTime);
		}

		tick(deltaTime);
	}

}