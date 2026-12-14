cmake_minimum_required(VERSION 3.16)

project(elastic-collision-simulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# SFML 3 (Homebrew's `sfml`, Arch) uses capitalized components and
# namespaced targets. SFML 2.5 and 2.6 (Debian, Ubuntu, Fedora) use
# lowercase components and un-namespaced targets. A failed SFML 3 search
# caches SFML_DIR as not found, so clear it before looking for SFML 2.
find_package(SFML 3 QUIET COMPONENTS Graphics Window System)
if(SFML_FOUND)
    set(ELASTIC_COLLISION_SFML_TARGETS SFML::Graphics SFML::Window SFML::System)
else()
    unset(SFML_DIR CACHE)
    find_package(SFML 2.5 QUIET COMPONENTS graphics window system)
    if(SFML_FOUND)
        set(ELASTIC_COLLISION_SFML_TARGETS sfml-graphics sfml-window sfml-system)
    else()
        message(FATAL_ERROR
            "SFML was not found. Install SFML 2.5 or newer (2.5, 2.6, or 3.x).\n"
            "If it is outside CMake's default search path, configure with\n"
            "  -DCMAKE_PREFIX_PATH=<prefix that contains lib/cmake/SFML>")
    endif()
endif()

add_executable(elastic-collision-simulator
    Colisoes/Bola.cpp
    Colisoes/Colisoes.cpp
    Colisoes/ControladorVetorial.cpp
    Colisoes/GerenciadorColisoes.cpp
    Colisoes/GerenciadorEventos.cpp
    Colisoes/GerenciadorGrafico.cpp
    Colisoes/ListaBolas.cpp
    Colisoes/Simulador.cpp
    Colisoes/stdafx.cpp
)

target_include_directories(elastic-collision-simulator PRIVATE Colisoes)
target_link_libraries(elastic-collision-simulator PRIVATE ${ELASTIC_COLLISION_SFML_TARGETS})

message(STATUS "Using SFML ${SFML_VERSION}")
