cmake_minimum_required(VERSION 3.29)
project(lab2game)

set(CMAKE_CXX_STANDARD 20)

set(SFML_DIR "C:/Users/hekpo/SFML-2.5.1/lib/cmake/SFML")

find_package(SFML 2.5 REQUIRED graphics window system)

add_executable(lab2game
        main.cpp

        Model/santa.cpp
        Model/game_world.cpp

        View/camera.cpp
        View/texture_manager.cpp
        View/background_renderer.cpp
        View/ui_renderer.cpp
        View/game_over_renderer.cpp

        Controller/game_controller.cpp
        Controller/input_controller.cpp
)

include_directories(
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Model
        ${CMAKE_CURRENT_SOURCE_DIR}/View
        ${CMAKE_CURRENT_SOURCE_DIR}/Controller
        C:/Users/hekpo/SFML-2.5.1/include
)

target_link_libraries(lab2game sfml-graphics sfml-window sfml-system)

if(WIN32)
    add_custom_command(TARGET lab2game POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "C:/Users/hekpo/SFML-2.5.1/bin/sfml-system-d-2.dll"
            $<TARGET_FILE_DIR:lab2game>
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "C:/Users/hekpo/SFML-2.5.1/bin/sfml-window-d-2.dll"
            $<TARGET_FILE_DIR:lab2game>
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "C:/Users/hekpo/SFML-2.5.1/bin/sfml-graphics-d-2.dll"
            $<TARGET_FILE_DIR:lab2game>
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "C:/Users/hekpo/SFML-2.5.1/bin/openal32.dll"
            $<TARGET_FILE_DIR:lab2game>
            COMMENT "Copying SFML DLL files..."
    )
endif()

add_custom_command(TARGET lab2game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/Resources
        $<TARGET_FILE_DIR:lab2game>/Resources
        COMMENT "Copying Resources folder..."
)

if(NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/Resources)
    file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/Resources)
    message(STATUS "Created Resources directory")
endif()