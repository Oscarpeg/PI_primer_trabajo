cmake_minimum_required(VERSION 3.10)
project(ProcesamientoImagenes)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(OpenCV 4 REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(${PROJECT_SOURCE_DIR}/include)

set(SOURCES
    main.cpp
    src/conversion_gris.cpp
    src/conversion_yuv.cpp
    src/conversion_hsv.cpp
)

add_executable(procesamiento ${SOURCES})
target_link_libraries(procesamiento ${OpenCV_LIBS})