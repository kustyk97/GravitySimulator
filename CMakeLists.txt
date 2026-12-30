cmake_minimum_required(VERSION 3.21)

project(GravitySimulator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/scenarios"
    DESTINATION "${CMAKE_CURRENT_BINARY_DIR}"
)

add_custom_target(copy_scenarios ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/scenarios"
        "${CMAKE_CURRENT_BINARY_DIR}/scenarios"
    COMMENT "Copying scenario files to the build directory"
)

add_library(gravity_simulation
    src/Simulation.cpp
    src/Simulation.h
    src/SimulationSerializer.cpp
    src/SimulationSerializer.h
)
target_include_directories(gravity_simulation PUBLIC src)
target_link_libraries(gravity_simulation PUBLIC Qt6::Core)

add_executable(GravitySimulator
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
    src/SimulationDataPanel.cpp
    src/SimulationDataPanel.h
    src/VectorInputWidget.cpp
    src/VectorInputWidget.h
    src/SimulationWidget.cpp
    src/SimulationWidget.h
)
target_link_libraries(GravitySimulator PRIVATE gravity_simulation Qt6::Widgets)
add_dependencies(GravitySimulator copy_scenarios)

if(MSVC)
    target_compile_options(gravity_simulation PRIVATE /W4 /permissive-)
    target_compile_options(GravitySimulator PRIVATE /W4 /permissive-)
else()
    target_compile_options(gravity_simulation PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(GravitySimulator PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(GravitySimulatorModelTests tests/SimulationTests.cpp)
    target_link_libraries(GravitySimulatorModelTests PRIVATE gravity_simulation)
    if(MSVC)
        target_compile_options(GravitySimulatorModelTests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(GravitySimulatorModelTests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME GravitySimulatorModelTests COMMAND GravitySimulatorModelTests)

    add_executable(GravitySimulatorSerializerTests
        tests/SimulationSerializerTests.cpp
    )
    target_link_libraries(GravitySimulatorSerializerTests PRIVATE gravity_simulation)
    if(MSVC)
        target_compile_options(GravitySimulatorSerializerTests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(GravitySimulatorSerializerTests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME GravitySimulatorSerializerTests COMMAND GravitySimulatorSerializerTests)

    add_executable(GravitySimulatorWidgetTests
        tests/SimulationWidgetTests.cpp
        src/MainWindow.cpp
        src/MainWindow.h
        src/SimulationDataPanel.cpp
        src/SimulationDataPanel.h
        src/VectorInputWidget.cpp
        src/VectorInputWidget.h
        src/SimulationWidget.cpp
        src/SimulationWidget.h
    )
    target_link_libraries(GravitySimulatorWidgetTests PRIVATE gravity_simulation Qt6::Widgets)
    if(MSVC)
        target_compile_options(GravitySimulatorWidgetTests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(GravitySimulatorWidgetTests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME GravitySimulatorWidgetTests COMMAND GravitySimulatorWidgetTests)
    set_tests_properties(GravitySimulatorWidgetTests PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
endif()
