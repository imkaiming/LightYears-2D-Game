/* different in debug and release mode */

#pragma once
#include <string>

std::string GetResourceDir()
{
// preprocessor directive
#ifdef NDEBUG // release mode
	return "assets/"; // it refers to the variables name in CMake
#else // in debug mode
	return "/home/kai/Documents/GitHub/LightYears-2D-Game/LightYearsGame/assets/";
#endif
}
