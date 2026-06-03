cmake_minimum_required(VERSION 3.22.1)
project("runstarandroid")

# Wymuszenie wyrównania pamięci do 16 KB dla kompatybilności z nowymi urządzeniami
if(ANDROID)
    set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,-z,max-page-size=16384")
    set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} -Wl,-z,max-page-size=16384")
endif()

# WŁĄCZAMY MODUŁ AUDIO
set(SFML_BUILD_AUDIO ON CACHE BOOL "" FORCE)

# 1. Dodajemy podprojekt SFML z Twojej ścieżki third_party
add_subdirectory(third_party/sfml/SFML-2.6.2)

# 2. Tworzymy naszą główną bibliotekę natywną
# Android wymaga, aby kod natywny był spakowany do biblioteki .so
add_library(runstarandroid SHARED run_star.cpp)

# 3. Wskazujemy ścieżki do nagłówków SFML, aby kompilator wiedział, gdzie szukać #include <SFML/...>
target_include_directories(runstarandroid PRIVATE
        third_party/sfml/SFML-2.6.2/include
)

# 4. Linkujemy wymagane moduły SFML oraz biblioteki systemowe Androida
# sfml-main jest wymagane na Androidzie, aby używać standardowego int main()
# Używamy --whole-archive, aby upewnić się, że symbol ANativeActivity_onCreate nie zostanie usunięty przez linker
target_link_libraries(runstarandroid
        -Wl,--whole-archive sfml-main -Wl,--no-whole-archive
        sfml-graphics
        sfml-window
        sfml-audio
        sfml-system
        android
        log
)