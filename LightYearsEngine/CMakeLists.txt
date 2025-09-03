#LIGHT YEARS ENGINE CMAKELISTS.TXT

set(SOURCES
	${CMAKE_CURRENT_SOURCE_DIR}/src/EntryPoint.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Application.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Level.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Actor.cpp 
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Object.cpp 
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/AssetConfig.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/AssetCache.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Utility.cpp)

set(HEADERS
	${CMAKE_CURRENT_SOURCE_DIR}/include/EntryPoint.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Application.inl
    ${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Application.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Core.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Level.inl
    ${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Level.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Actor.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Object.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/AssetCache.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/AssetConfig.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Utility.h)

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

# specify the libraries to the linker 
target_link_libraries(${LIGHT_YEARS_ENGINE_TARGET_NAME} PUBLIC sfml-graphics)
target_link_libraries(${LIGHT_YEARS_ENGINE_TARGET_NAME} PUBLIC sfml-system)
target_link_libraries(${LIGHT_YEARS_ENGINE_TARGET_NAME} PUBLIC sfml-window)
target_link_libraries(${LIGHT_YEARS_ENGINE_TARGET_NAME} PUBLIC sfml-audio)
target_link_libraries(${LIGHT_YEARS_ENGINE_TARGET_NAME} PUBLIC nlohmann_json::nlohmann_json)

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
endif()