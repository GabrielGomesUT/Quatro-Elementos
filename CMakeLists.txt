cmake_minimum_required(VERSION 3.16...3.28)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "" FORCE)

project(MeuJogoSFML)

set(CMAKE_WARN_DEPRECATED OFF CACHE BOOL "" FORCE)
set(CMAKE_POLICY_DEFAULT_CMP0177 OLD)

set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.2
)
FetchContent_MakeAvailable(SFML)

# Busca automaticamente todos os .cpp dentro de src/ e suas subpastas
file(GLOB_RECURSE FONTES CONFIGURE_DEPENDS "src/*.cpp")

add_executable(MeuJogoFinal ${FONTES})

target_include_directories(MeuJogoFinal PRIVATE include)

target_link_libraries(MeuJogoFinal PRIVATE sfml-graphics sfml-window sfml-system)