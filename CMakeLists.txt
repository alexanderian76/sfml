cmake_minimum_required(VERSION 3.10)

# Имя вашего проекта
project(MyProject)

# Добавление стандартов C++17 (можно изменить на CXX20 или CXX23)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# Указание всех исходных файлов
set(SOURCES
    main.cpp
    ./Levels/LevelManager.cpp
    ./Loot/LootManager.cpp
    GlobalObjects.cpp
    ObjectController.cpp
    PlayerController.cpp
    Camera.cpp
    ./utils/utils.cpp
    ./Enemy/Enemy.cpp
    ./Enemy/EnemySpawner.cpp
    ./NPC/NPC.cpp
    ./NPC/NPCSpawner.cpp
    ./NPC/NPCDialogueWindow.cpp
)

find_package(SFML COMPONENTS Graphics Window System Audio Network REQUIRED)

# Создание исполняемого файла
add_executable(${PROJECT_NAME} ${SOURCES})

if(APPLE)
target_link_libraries(${PROJECT_NAME}
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
    sfml-network
    tbb
    "-framework CoreFoundation"
)
else()
target_link_libraries(${PROJECT_NAME}
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
    sfml-network
    tbb
)
endif()

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets/ 
     DESTINATION ${CMAKE_BINARY_DIR}/assets)