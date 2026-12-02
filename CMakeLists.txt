cmake_minimum_required(VERSION 3.21)

project(ElectricityPrediction LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

add_executable(electricity_app WIN32
    app/main.cpp
)
target_link_libraries(electricity_app PRIVATE Qt6::Widgets Qt6::Network)

if(WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt
        HINTS "${CMAKE_PREFIX_PATH}/bin"
        REQUIRED
    )
    add_custom_command(TARGET electricity_app POST_BUILD
        COMMAND "${WINDEPLOYQT_EXECUTABLE}" --no-translations --compiler-runtime
                "$<TARGET_FILE:electricity_app>"
        COMMENT "Copying Qt runtime files beside electricity_app.exe"
    )
endif()
