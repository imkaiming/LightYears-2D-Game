#pragma once
#include "framework/Level.h"

namespace ly {
    template <typename LevelType>
    weak<LevelType> Application::loadLevel() {
        static_assert(std::is_base_of_v<Level, LevelType>, "LevelType must inherit from Level");

        // construction by copy
        shared<LevelType> newLevel = std::make_shared<LevelType>(this);
        mLevel = newLevel; // the application is the owner of the level

        return weak<LevelType>(newLevel); // return a weak pointer which act like an observer
    }
}