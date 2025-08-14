cmake_minimum_required (VERSION 3.31.6)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("LightYears"
	VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# create a custom variable.
set(LIGHT_YEARS_GAME_TARGET_NAME LightYears)

add_subdirectory(LightYears)

# set() : variables follow CMake's variable scoping rules (directory-based)
# set(MY_COMPILE_FLAGS "-Wall -Wextra")
# set_property() : properties are attached to specific objects and follow their own inheritance patterns
# set_property(TARGET my_target PROPERTY COMPILE_FLAGS "-Wall -Wextra")


if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET LightYears PROPERTY CXX_STANDARD 20)
endif()