cmake_minimum_required(VERSION 3.21)
project(CPU_Scheduling_Simulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Your exact Qt kit: Qt 6.12.1, MSVC 2022 64-bit
list(APPEND CMAKE_PREFIX_PATH "C:/Qt/6.12.1/msvc2022_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(${PROJECT_NAME} WIN32
    main.cpp
    MainWindow.h
    MainWindow.cpp
    GanttChartWidget.h
    GanttChartWidget.cpp
    CardFrame.h
    ArrowComboBox.h
    Theme.h
    Process.h
    SchedulingAlgorithms.h
    SchedulingAlgorithms.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8 /W3)
endif()

# Copy the Qt DLLs next to the .exe after every build so it runs from Visual Studio.
if(WIN32)
    get_filename_component(QT_BIN_DIR "${Qt6_DIR}/../../../bin" ABSOLUTE)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${QT_BIN_DIR}" NO_DEFAULT_PATH)
    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND "${WINDEPLOYQT_EXECUTABLE}" --no-translations "$<TARGET_FILE:${PROJECT_NAME}>"
            COMMENT "Running windeployqt")
    endif()
endif()
