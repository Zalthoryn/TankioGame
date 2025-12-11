cmake_minimum_required(VERSION 3.10)
project(TankioGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Настройки компиляции
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_definitions(-DDEBUG)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -O0")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")
endif()

# Поиск SFML
find_package(SFML 2.5 COMPONENTS graphics window system audio network REQUIRED)

# Исходные файлы
set(SOURCES
    main.cpp
    
    # Core
    src/core/Game.cpp
    
    # Entities
    src/entities/Tank.cpp
    src/entities/Bullet.cpp
    src/entities/SniperTank.cpp
    src/entities/SpeedyTank.cpp
    src/entities/HeavySniperTank.cpp
    src/entities/MasterSniperTank.cpp
    src/entities/DoubleHeavyTank.cpp
    src/entities/SwiftTank.cpp
    src/entities/EliteSniperTank.cpp
    
    # Managers
    src/managers/AudioManager.cpp
    src/managers/Config.cpp
    src/managers/StatsManager.cpp
    src/managers/SaveManager.cpp
    
    # Maps
    src/maps/Map.cpp
    src/maps/MapLoader.cpp
    
    # UI
    src/ui/MenuManager.cpp
    
    # Utils
    src/utils/TankFactory.cpp
    src/utils/PathSmoother.cpp
)

# Заголовочные файлы
set(HEADERS
    # Core
    src/core/Game.h
    src/core/GameState.h
    src/core/GameObject.h
    
    # Entities
    src/entities/Tank.h
    src/entities/Bullet.h
    src/entities/BulletPool.h
    src/entities/BasicTank.h
    src/entities/FastTank.h
    src/entities/HeavyTank.h
    src/entities/SniperTank.h
    src/entities/SpeedyTank.h
    src/entities/HeavySniperTank.h
    src/entities/MasterSniperTank.h
    src/entities/DoubleHeavyTank.h
    src/entities/SwiftTank.h
    src/entities/EliteSniperTank.h
    
    # Managers
    src/managers/AudioManager.h
    src/managers/Config.h
    src/managers/StatsManager.h
    src/managers/SaveManager.h
    
    # Maps
    src/maps/Map.h
    src/maps/MapLoader.h
    
    # UI
    src/ui/MenuManager.h
    
    # Utils
    src/utils/TankFactory.h
    src/utils/PathSmoother.h
)

# Создаем исполняемый файл
add_executable(TankioGame ${SOURCES} ${HEADERS})

# Подключаем SFML
target_link_libraries(TankioGame 
    sfml-graphics 
    sfml-window 
    sfml-system 
    sfml-audio 
    sfml-network
)

# Копируем ресурсы
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_custom_command(TARGET TankioGame POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        ${CMAKE_BINARY_DIR}/assets
    )
endif()

# Настройки для Windows
if(WIN32)
    # Копируем DLL файлы SFML (убедитесь, что пути правильные)
    add_custom_command(TARGET TankioGame POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${SFML_DIR}/bin/sfml-graphics-3.dll
        ${CMAKE_CURRENT_BINARY_DIR}/
    )
    add_custom_command(TARGET TankioGame POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${SFML_DIR}/bin/sfml-window-3.dll
        ${CMAKE_CURRENT_BINARY_DIR}/
    )
    add_custom_command(TARGET TankioGame POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${SFML_DIR}/bin/sfml-system-3.dll
        ${CMAKE_CURRENT_BINARY_DIR}/
    )
    add_custom_command(TARGET TankioGame POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${SFML_DIR}/bin/sfml-audio-3.dll
        ${CMAKE_CURRENT_BINARY_DIR}/
    )
	add_custom_command(TARGET TankioGame POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${SFML_DIR}/bin/sfml-network-3.dll
        ${CMAKE_CURRENT_BINARY_DIR}/
    )
endif()