cmake_minimum_required(VERSION 4.0)

project(isosurf)

# Find includes in corresponding build directories
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# This variable is used to locate the bin directory where the ctg
# application will be installed
set(CMAKE_INSTALL_PREFIX
    ${PROJECT_SOURCE_DIR}/..
    CACHE PATH "Project bin directory" FORCE)

add_definitions(-DNOMINMAX -D_CRT_SECURE_NO_WARNINGS -D_SCL_SECURE_NO_WARNINGS)
add_definitions(-D_USE_MATH_DEFINES)

#add current dir to include search path
include_directories(${PROJECT_SOURCE_DIR})

add_subdirectory(util)
set(LIB_LIST ${LIB_LIST} util)

# build command line executable ifsTest
add_subdirectory(cli)
