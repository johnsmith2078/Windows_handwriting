cmake_minimum_required(VERSION 3.16)
project(Windows_handwriting)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required Qt6 components
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets AxContainer Quick Qml Core5Compat)

# Enable Qt MOC, UIC, and RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Define QT_DEPRECATED_WARNINGS
add_definitions(-DQT_DEPRECATED_WARNINGS)

# Source files
set(SOURCES
    hand/handsinput.cpp
    main.cpp
    DlgMain.cpp
)

# Header files
set(HEADERS
    DlgMain.h
    hand/handsinput.h
)

# UI files
set(FORMS
    DlgMain.ui
)

# Resource files
set(RESOURCES
    qml.qrc
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${FORMS} ${RESOURCES})

# Link Qt libraries
target_link_libraries(${PROJECT_NAME}
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::AxContainer
    Qt6::Quick
    Qt6::Qml
    Qt6::Core5Compat
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    C:/MicrosoftTablet/Include
)

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_CURRENT_SOURCE_DIR}/build/bin
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_CURRENT_SOURCE_DIR}/build/bin
)