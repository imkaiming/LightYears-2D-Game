#LIGHT YEARS PROJECT CMAKELISTS.TXT

cmake_minimum_required (VERSION 3.31.6)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

set(PROJECT_NAME LightYears)

project (${PROJECT_NAME}
	VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# set() : variables follow CMake's variable scoping rules (directory-based)
# set(MY_COMPILE_FLAGS "-Wall -Wextra")
# set_property() : properties are attached to specific objects and follow their own inheritance patterns
# set_property(TARGET my_target PROPERTY COMPILE_FLAGS "-Wall -Wextra")


include(FetchContent) # loads and executes another CMake file or module

set(SFML_LIB_NAME SFML)
set(FETCHCONTENT_QUIET FALSE)
#set(FETCHCONTENT_BASE_DIR ${CMAKE_SOURCE_DIR}/external) # so the package will be downloaded one
set(FETCHCONTENT_FULLY_DISCONNECTED OFF)  # After first download : set this to OFF if you want to not download anything from internet
set(BUILD_SHARED_LIBS OFF)


FetchContent_Declare(
	${SFML_LIB_NAME}
	GIT_REPOSITORY	https://github.com/SFML/SFML	# the master sfml
	GIT_TAG 3.0.0								# the version of git
	GIT_SHALLOW TRUE								# repos can link to other repos : deep copy
	SOURCE_DIR ${CMAKE_SOURCE_DIR}/external/sfml
)


set(JSON_LIB_NAME json)
set(JSON_BuildTests OFF CACHE INTERNAL "")
set(JSON_Install OFF CACHE INTERNAL "")

FetchContent_Declare(
	${JSON_LIB_NAME}
    GIT_REPOSITORY https://github.com/nlohmann/json
    GIT_TAG v3.11.3
	GIT_SHALLOW TRUE
	SOURCE_DIR ${CMAKE_SOURCE_DIR}/external/json
)

#message(STATUS "Downloading external dependencies...")
FetchContent_MakeAvailable(${SFML_LIB_NAME} ${JSON_LIB_NAME})


# create a custom variable.
set(LIGHT_YEARS_ENGINE_TARGET_NAME LightYearsEngine)
set(LIGHT_YEARS_GAME_TARGET_NAME LightYearsGame)

add_subdirectory(LightYearsEngine)
add_subdirectory(LightYearsGame)

# if (CMAKE_VERSION VERSION_GREATER 3.12)
#   set_property(TARGET LightYears PROPERTY CXX_STANDARD 20)
# endif()