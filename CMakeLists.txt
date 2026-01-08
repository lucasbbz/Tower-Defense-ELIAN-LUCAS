cmake_minimum_required(VERSION 3.16)
project(TowerDefense VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# On récupère tous les fichiers .cpp du dossier src
file(GLOB SOURCES src/*.cpp)

# On ajoute nos fichiers .cpp
add_executable(TowerDefense ${SOURCES})

# On montre où sont nos headers
target_include_directories(TowerDefense PRIVATE include)

# Chemin vers SFML compilé depuis la source
set(SFML_DIR "/opt/homebrew/Cellar/sfml@2/2.6.2_1/lib/cmake/SFML")

# On cherche SFML 2.5 complet
find_package(SFML 2 REQUIRED COMPONENTS graphics window system)

target_include_directories(TowerDefense PRIVATE /opt/homebrew/Cellar/sfml@2/2.6.2_1/include)

# On lie SFML à notre projet
target_link_libraries(TowerDefense PRIVATE
    ${SFML_LIBRARIES}
    sfml-graphics
    sfml-window
    sfml-system
)
