#LIGHT YEARS GAME CMAKELISTS.TXT

set(SOURCES
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/GameApplication.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/player/Player.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/spaceship/Spaceship.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/bullet/Bullet.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/bullet/BlueLaserBullet.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/gameplay/HealthComponent.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/gameplay/WeaponHandlerComponent.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/weapon/Weapon.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/weapon/BlueLaserWeapon.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/vfx/Explosion.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/factory/WeaponFactory.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/enemy/Vanguard.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/enemy/EnemySpaceship.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/level/GameLevelOne.cpp
)

set(HEADERS
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/GameApplication.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/interface/IMovable.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/interface/IShootable.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/interface/IWeaponHandler.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/player/Player.h	
	${CMAKE_CURRENT_SOURCE_DIR}/include/spaceship/Spaceship.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/bullet/Bullet.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/bullet/BulletPool.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/bullet/BulletPool.inl
	${CMAKE_CURRENT_SOURCE_DIR}/include/bullet/BlueLaserBullet.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/bullet/BulletPool.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/gameplay/HealthComponent.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/gameplay/WeaponHandlerComponent.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/weapon/Weapon.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/weapon/BlueLaserWeapon.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/factory/WeaponConfig.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/factory/BulletRuntime.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/factory/WeaponFactory.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/vfx/Explosion.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/enemy/Vanguard.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/enemy/EnemySpaceship.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/level/GameLevelOne.h 
)

add_executable (${LIGHT_YEARS_GAME_TARGET_NAME} 
				${SOURCES}
				${HEADERS} )


# specify the headers location to the pre processor
# so it can connect them with the cpp files
target_include_directories(${LIGHT_YEARS_GAME_TARGET_NAME} 
		PUBLIC
		${CMAKE_CURRENT_SOURCE_DIR}/include
)

# specify the libraries to the linker 
target_link_libraries(${LIGHT_YEARS_GAME_TARGET_NAME} PUBLIC ${LIGHT_YEARS_ENGINE_TARGET_NAME})

if(SFML_VERSION VERSION_LESS 3.0.0)
	function(CopyLibDirectoryToTarget LIB_NAME TARGET_NAME)
		add_custom_command(
			TARGET ${TARGET_NAME}
			POST_BUILD
			COMMAND
			${CMAKE_COMMAND} -E copy_directory
			$<TARGET_FILE_DIR:${LIB_NAME}>
			$<TARGET_FILE_DIR:${TARGET_NAME}>
			)
	endfunction()
CopyLibDirectoryToTarget(${LIGHT_YEARS_ENGINE_TARGET_NAME} ${LIGHT_YEARS_GAME_TARGET_NAME})
endif()


## copy the assets folder into the build  ##
set(RESOURCE_FOLDER_NAME "assets")
set(RESOURCE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/${RESOURCE_FOLDER_NAME}")

add_custom_command(
	TARGET ${LIGHT_YEARS_GAME_TARGET_NAME}
	POST_BUILD
	COMMAND
	${CMAKE_COMMAND} -E copy_directory
	${RESOURCE_SOURCE_DIR}
	$<TARGET_FILE_DIR:${LIGHT_YEARS_GAME_TARGET_NAME}>/${RESOURCE_FOLDER_NAME}
)

## add the config file to configure the path directory depending on the build mode
configure_file(
	"config.h.in"
	"${CMAKE_CURRENT_SOURCE_DIR}/include/config.h"
	ESCAPE_QUOTES
)

## copy the json file into the build folder 
set(JSON_FILE_NAME "assets.json")

add_custom_command(
	TARGET ${LIGHT_YEARS_GAME_TARGET_NAME}
	POST_BUILD
	COMMAND 	
	${CMAKE_COMMAND} -E copy "${CMAKE_CURRENT_SOURCE_DIR}/${JSON_FILE_NAME}" 
	"$<TARGET_FILE_DIR:${LIGHT_YEARS_GAME_TARGET_NAME}>/${JSON_FILE_NAME}" 
    COMMENT "Copying ${ASSET_JSON_FILE_NAME} to build directory"

)