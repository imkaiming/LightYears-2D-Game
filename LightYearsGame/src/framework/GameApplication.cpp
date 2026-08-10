#include "framework/GameApplication.h"
#include "level/GameLevelOne.h"
#include "framework/AssetCache.h"
#include "framework/AssetLookUp.h"

#include "config.h"

// implementation of the entry point method
ly::Application* GetApplication()
{
    return new ly::GameApplication{};
}

namespace ly
{
    // calling the application constructor because it is not the default one
    GameApplication::GameApplication()
        : Application{980, 980, "Light Years", sf::Style::Titlebar | sf::Style::Close}
    {
        AssetLookUp::getInstance().loadFromFile("assets.json");
        AssetLookUp::getInstance().printAll();
        AssetCache::getInstance().setAssetRootDirectory(GetResourceDir());

        weak<GameLevelOne> lvl = loadLevel<GameLevelOne>();
        lvl.lock()->runLevel();

        AssetCache::getInstance().printAll();
    }
}