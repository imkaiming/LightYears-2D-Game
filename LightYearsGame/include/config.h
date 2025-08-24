/* different in debug and release mode */

#pragma once
#include <string>

std::string GetResourceDir()
{
// preprocessor directive
#ifdef NDEBUG // release mode
	return "assets/"; // it refers to the variables name in CMake
#else // in debug mode
	return "C:/Users/user/source/repos/LightYears/LightYearsGame/assets/";
#endif
}
