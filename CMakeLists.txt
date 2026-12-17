cmake_minimum_required(VERSION 4.1.2)
project(Game VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(RENDER_BACKEND "SFML" CACHE STRING "Rendering backend")
set_property(CACHE RENDER_BACKEND PROPERTY STRINGS SDL3 SFML)


if((DEFINED ENV{TERMUX_VERSION} OR "$ENV{PREFIX}" MATCHES "com\\.termux") AND NOT DEFINED ANDROID_NDK)
	set(TARGET_PLATFORM "TERMUX")
elseif(ANDROID)
	set(TARGET_PLATFORM "ANDROID")
elseif(WIN32)
	set(TARGET_PLATFORM "WINDOWS")
else()
	set(TARGET_PLATFORM "LINUX")
endif()


include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_supported OUTPUT error)
if(ipo_supported)
	set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
else()
	message(WARNING "IPO / LTO is not supported: ${error}")
endif()

include(FetchContent)

if(TARGET_PLATFORM STREQUAL "ANDROID")
	if(NOT RENDER_BACKEND STREQUAL "SFML")
		message(FATAL_ERROR "The Android build currently supports only RENDER_BACKEND=SFML.")
	endif()

	set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)
	set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
	set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
	set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
	set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "" FORCE)

	FetchContent_Declare(SFML
		GIT_REPOSITORY https://github.com/SFML/SFML.git
		GIT_TAG 3.1.0 GIT_SHALLOW ON EXCLUDE_FROM_ALL SYSTEM)
	FetchContent_Declare(EnTT
		GIT_REPOSITORY https://github.com/skypjack/entt.git
		GIT_TAG v4.0.0 GIT_SHALLOW ON EXCLUDE_FROM_ALL SYSTEM)
	FetchContent_Declare(glm
		GIT_REPOSITORY https://github.com/g-truc/glm.git
		GIT_TAG 1.0.3 GIT_SHALLOW ON EXCLUDE_FROM_ALL SYSTEM)
	FetchContent_MakeAvailable(SFML EnTT glm)
elseif(TARGET_PLATFORM STREQUAL "TERMUX")
	find_package(EnTT CONFIG REQUIRED)
	find_package(glm CONFIG REQUIRED)

	if(RENDER_BACKEND STREQUAL "SDL3")
		find_package(SDL3 CONFIG REQUIRED)
	elseif(RENDER_BACKEND STREQUAL "SFML")
		find_package(SFML 3 CONFIG REQUIRED COMPONENTS Graphics Window System)
	else()
		message(FATAL_ERROR "Unsupported rendering backend: ${RENDER_BACKEND}")
	endif()
endif()

if(RENDER_BACKEND STREQUAL "SFML")
	set(RENDER_MODULE "Render/SFML")
elseif(RENDER_BACKEND STREQUAL "SDL3")
	set(RENDER_MODULE "Render/SDL3")
endif()

file(GLOB_RECURSE MODULE_INTERFACE_FILES CONFIGURE_DEPENDS
	"Game/*.cppm"
	"${RENDER_MODULE}/*.cppm")

if(TARGET_PLATFORM STREQUAL "ANDROID")
	# AndroidManifest.xml requests the library name "game" -> libgame.so.
	add_library(game SHARED)
	set(GAME_TARGET game)
elseif(TARGET_PLATFORM STREQUAL "TERMUX")
	add_executable(Game)
	set(GAME_TARGET Game)
endif()

target_sources(${GAME_TARGET}
	PRIVATE main.cpp
	PUBLIC FILE_SET CXX_MODULES FILES ${MODULE_INTERFACE_FILES})

target_link_libraries(${GAME_TARGET} PRIVATE EnTT::EnTT glm::glm)

if(RENDER_BACKEND STREQUAL "SFML")
	target_link_libraries(${GAME_TARGET} PRIVATE SFML::Graphics SFML::Window SFML::System)
	if(TARGET_PLATFORM STREQUAL "ANDROID")
		target_link_libraries(${GAME_TARGET} PRIVATE SFML::Main)
	endif()
elseif(RENDER_BACKEND STREQUAL "SDL3")
	target_link_libraries(${GAME_TARGET} PRIVATE SDL3::SDL3)
endif()
