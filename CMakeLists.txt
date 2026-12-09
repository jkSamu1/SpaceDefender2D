cmake_minimum_required(VERSION 3.28)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

project(SpaceDefender2D VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Scarica SFML 3.0 automaticamente da GitHub
include(FetchContent)
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        3.0.0
)
FetchContent_MakeAvailable(SFML)

# Copia la cartella assets nella cartella di output dei binari (build)
file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})

# Crea l'eseguibile del gioco
add_executable(Tappa01 src/Tappa01/main.cpp)
# Collega i moduli 2D, Finestra, Sistema e Audio di SFML 3.0
target_link_libraries(Tappa01 PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)

add_executable(Tappa02 src/Tappa02/main.cpp)
target_link_libraries(Tappa02 PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)

add_executable(Tappa03 src/Tappa03/main.cpp)
target_link_libraries(Tappa03 PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)

add_executable(Tappa04 src/Tappa04/main.cpp)
target_link_libraries(Tappa04 PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)

add_executable(Tappa05 src/Tappa05/main.cpp)
target_link_libraries(Tappa05 PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)

add_executable(Tappa06 src/Tappa06/main.cpp)
target_link_libraries(Tappa06 PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)
add_custom_command(TARGET Tappa06 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:Tappa06>/assets
)

add_executable(Tappa07 src/Tappa07/main.cpp)
target_link_libraries(Tappa07 PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)
add_custom_command(TARGET Tappa07 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:Tappa06>/assets
)