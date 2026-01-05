cmake_minimum_required( VERSION 3.20 )
project( fauxpos )

set( CMAKE_INCLUDE_CURRENT_DIR ON )
set( CMAKE_AUTOMOC ON )
set( CMAKE_AUTORCC ON )
set( CMAKE_AUTOUIC ON )
set( CMAKE_AUTOUIC_SEARCH_PATHS ui )

set( CMAKE_CXX_STANDARD 23 )
set( CMAKE_CXX_STANDARD_REQUIRED ON )
set( CMAKE_CXX_EXTENSIONS OFF )

find_package(Qt6 COMPONENTS Core Widgets Network REQUIRED)

file( GLOB_RECURSE files src/*.h src/*.cpp res/resources.qrc ui/*.ui )

# Add executable with all sources, headers, and UI files
add_executable( ${PROJECT_NAME} ${files} )

# Link against Qt6 libraries. 
# This automatically handles include directories.
target_link_libraries( ${PROJECT_NAME} PRIVATE Qt6::Core Qt6::Widgets Qt6::Network )

# If you have local headers in 'src', it is good practice to include it here
target_include_directories( ${PROJECT_NAME} PRIVATE src )