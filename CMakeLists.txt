project(viz)
cmake_minimum_required( VERSION 3.11 )

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

set(EXTERN_DIR ${PROJECT_SOURCE_DIR}/extern)
set(BUILD_opencv_java OFF)
set(BUILD_opencv_python OFF)

# add_subdirectory(${EXTERN_DIR}/openblas)
add_subdirectory(${EXTERN_DIR}/opencv)



set(SRC 
    src/main.cpp
)
include_directories( ${PROJECT_SOURCE_DIR}/include)

add_executable( ${PROJECT_NAME} ${SRC})
add_library( ${PROJECT_NAME}_static ${SRC})

include_directories( ${OpenCV_INCLUDE_DIRS} )
target_link_libraries( ${PROJECT_NAME} ${OpenCV_LIB_DIR} )
