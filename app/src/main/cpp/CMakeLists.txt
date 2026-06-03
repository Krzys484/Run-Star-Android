cmake_minimum_required(VERSION 3.22.1)
project("runstarandroid")

if(ANDROID)
    set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,-z,max-page-size=16384")
    set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} -Wl,-z,max-page-size=16384")
endif()

set(SFML_BUILD_AUDIO ON CACHE BOOL "" FORCE)

add_subdirectory(third_party/sfml/SFML-2.6.2)

add_library(runstarandroid SHARED
    core/main.cpp
    core/Game.cpp
    entities/Player.cpp
    managers/EnemyManager.cpp
    managers/OctagonManager.cpp
    managers/BulletManager.cpp
    managers/ResourceManager.cpp
    utils/Utils.cpp
)

target_include_directories(runstarandroid PRIVATE
    third_party/sfml/SFML-2.6.2/include
    core
    entities
    managers
    utils
    .
)

target_link_libraries(runstarandroid
    -Wl,--whole-archive sfml-main -Wl,--no-whole-archive
    sfml-graphics
    sfml-window
    sfml-audio
    sfml-system
    android
    log
)
