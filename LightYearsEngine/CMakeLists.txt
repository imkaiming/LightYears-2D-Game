#LIGHT YEARS ENGINE CMAKELISTS.TXT

set(SOURCES
	${CMAKE_CURRENT_SOURCE_DIR}/src/EntryPoint.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Application.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Level.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Actor.cpp 
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Object.cpp 
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/AssetLookUp.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/AssetCache.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/PhysicSystem.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/TimerManager.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Utility.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/vfx/Particle.cpp
)

set(HEADERS
	${CMAKE_CURRENT_SOURCE_DIR}/include/EntryPoint.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Application.inl
    ${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Application.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Core.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Level.inl
    ${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Level.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Actor.h 
    ${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Delegate.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Object.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/AssetCache.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/AssetLookUp.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Utility.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/TimerManager.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/PhysicSystem.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/vfx/Particle.h
)

add_library (${LIGHT_YEARS_ENGINE_TARGET_NAME} STATIC
				${SOURCES}
				${HEADERS} 
)

# specify the headers location to the pre processor
# so it can connect them with the cpp files
target_include_directories(${LIGHT_YEARS_ENGINE_TARGET_NAME} 
		PUBLIC
		${CMAKE_CURRENT_SOURCE_DIR}/include
		# ${nlohmann_json_SOURCE_DIR}/single_include
)	

message(STATUS "Downloading external dependencies...")

FetchContent_Declare(
	${SFML_LIB_NAME}
	GIT_REPOSITORY	https://github.com/SFML/SFML	# the master sfml
	GIT_TAG 3.0.0								# the version of git
	GIT_SHALLOW TRUE								# repos can link to other repos : deep copy
	#SOURCE_DIR ${CMAKE_SOURCE_DIR}/external/sfml
)

FetchContent_MakeAvailable(${SFML_LIB_NAME})

# specify the libraries to the linker 
target_link_libraries(${LIGHT_YEARS_ENGINE_TARGET_NAME} PUBLIC sfml-graphics)
target_link_libraries(${LIGHT_YEARS_ENGINE_TARGET_NAME} PUBLIC sfml-system)
target_link_libraries(${LIGHT_YEARS_ENGINE_TARGET_NAME} PUBLIC sfml-window)
target_link_libraries(${LIGHT_YEARS_ENGINE_TARGET_NAME} PUBLIC sfml-audio)

set(BOX2D_LIB_NAME Box2D)

FetchContent_Declare(
	${BOX2D_LIB_NAME}
    GIT_REPOSITORY https://github.com/erincatto/box2d.git
    GIT_TAG v3.1.1
	GIT_SHALLOW FALSE
)

FetchContent_MakeAvailable(${BOX2D_LIB_NAME})

target_link_libraries(${LIGHT_YEARS_ENGINE_TARGET_NAME} PUBLIC box2d)

set(JSON_LIB_NAME nlohmann_json)
set(JSON_BuildTests OFF CACHE INTERNAL "")
set(JSON_Install OFF CACHE INTERNAL "")

FetchContent_Declare(
	${JSON_LIB_NAME}
    GIT_REPOSITORY https://github.com/nlohmann/json
    GIT_TAG v3.11.3
	GIT_SHALLOW TRUE
	#SOURCE_DIR ${CMAKE_SOURCE_DIR}/external/json
)

FetchContent_MakeAvailable(${JSON_LIB_NAME})

target_link_libraries(${LIGHT_YEARS_ENGINE_TARGET_NAME} PUBLIC ${JSON_LIB_NAME})


## copying the SFML in 
if(SFML_VERSION VERSION_LESS 3.0.0)
	function(CopyLibToTarget LIB_NAME TARGET_NAME)
		add_custom_command(
			TARGET ${TARGET_NAME}
			POST_BUILD
			COMMAND
			${CMAKE_COMMAND} -E copy_if_different
			$<TARGET_FILE:${LIB_NAME}>
			$<TARGET_FILE_DIR:${TARGET_NAME}>
			)
	endfunction()
	CopyLibToTarget(sfml-graphics ${LIGHT_YEARS_ENGINE_TARGET_NAME})
	CopyLibToTarget(sfml-system ${LIGHT_YEARS_ENGINE_TARGET_NAME})
	CopyLibToTarget(sfml-window ${LIGHT_YEARS_ENGINE_TARGET_NAME})
	CopyLibToTarget(sfml-audio ${LIGHT_YEARS_ENGINE_TARGET_NAME})
	CopyLibToTarget(box2d ${LIGHT_YEARS_ENGINE_TARGET_NAME})
	#CopyLibToTarget(json ${LIGHT_YEARS_ENGINE_TARGET_NAME}) headers only no dll to copy 
endif()