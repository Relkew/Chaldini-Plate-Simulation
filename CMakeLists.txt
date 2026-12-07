cmake_minimum_required(VERSION 3.20)
project(Final_Project)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optimized build by default when building from the command line
# (CLion profiles set their own build type, so this only affects plain `cmake` runs)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Point CMake directly to the SFML 2 folder installed by Homebrew
set(CMAKE_PREFIX_PATH "/opt/homebrew/opt/sfml@2")

# 1. Create the executable target
add_executable(Final_Project
        main.cpp
        ChladniPlate.cpp
        ChladniPlate.h
        SandParticle.cpp
        SandParticle.h
        Simulation.cpp
        Simulation.h
)

# 2. Find the SFML 2.x package
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# 3. Link the libraries
target_link_libraries(Final_Project sfml-graphics sfml-window sfml-system)