cmake_minimum_required(VERSION 3.27)
project(viz VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
	set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()

option(VIZ_ENABLE_VCPKG "Build with dependencies resolved through vcpkg toolchain" ON)
option(VIZ_BUILD_XFACE "Build xface Python extension target" ON)
option(VIZ_ENABLE_SIMPLEALIGN "Enable private SimpleAlign backend for xface" OFF)
set(VIZ_SIMPLEALIGN_DIR "${CMAKE_SOURCE_DIR}/xface/3rdParty/SimpleAlign" CACHE PATH "Path to private SimpleAlign source directory")

set(SRC
    src/main.cpp
	src/xread.cpp
	src/dbuf.cpp
	src/read.cpp
)

set(HEADER
"include/xread.h"
"include/expose_python.h"
)

set(SSI_HEADER
include/stream_tracker.h
)

set(SSI_SRC
src/stream_tracker.cpp
)

set(SHARED_HEADER
"include/xread.h"
"include/vizshared.h"
"include/py_tracker/py_tracker.h"
)

set(SHARED_SRC
	src/xread.cpp
	src/vizshared.cpp
	src/py_tracker/py_tracker.cpp
)

find_package(Python3 3.11 REQUIRED COMPONENTS Interpreter Development NumPy)
find_package(OpenCV CONFIG REQUIRED)
find_package(dlib CONFIG REQUIRED)
find_package(Boost REQUIRED COMPONENTS python)

set(VIZ_BOOST_PYTHON_TARGET "")
foreach(_boost_python_target IN ITEMS
	Boost::python
	Boost::python3
	Boost::python312
	Boost::python311
	Boost::python310
	Boost::python39
)
	if(TARGET ${_boost_python_target})
		set(VIZ_BOOST_PYTHON_TARGET ${_boost_python_target})
		break()
	endif()
endforeach()

if(NOT VIZ_BOOST_PYTHON_TARGET)
	message(FATAL_ERROR "Could not find a Boost.Python imported target. Ensure boost-python is installed and matches Python3.")
endif()

set(VIZ_OPENCV_LINK_TARGETS ${OpenCV_LIBS})
if(TARGET OpenCV::OpenCV)
	set(VIZ_OPENCV_LINK_TARGETS OpenCV::OpenCV)
endif()

if(NOT VIZ_OPENCV_LINK_TARGETS)
	message(FATAL_ERROR "OpenCV was found but no link libraries were exposed.")
endif()

add_executable(${PROJECT_NAME} ${SRC} ${HEADER})
add_library(ssidlib SHARED ${SSI_SRC} ${SSI_HEADER})
add_library(vizshared SHARED ${SHARED_SRC} ${SHARED_HEADER})

target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_include_directories(ssidlib PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_include_directories(vizshared PRIVATE ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(${PROJECT_NAME} PRIVATE ${VIZ_OPENCV_LINK_TARGETS} dlib::dlib)
target_link_libraries(ssidlib PRIVATE ${VIZ_OPENCV_LINK_TARGETS} dlib::dlib)
target_link_libraries(vizshared PRIVATE ${VIZ_OPENCV_LINK_TARGETS} dlib::dlib Python3::Python ${VIZ_BOOST_PYTHON_TARGET})
target_include_directories(vizshared SYSTEM PRIVATE ${Python3_INCLUDE_DIRS} ${Python3_NumPy_INCLUDE_DIRS})

set_target_properties(vizshared PROPERTIES OUTPUT_NAME "viz")
set_target_properties(vizshared PROPERTIES SUFFIX ".pyd")

if(VIZ_BUILD_XFACE)
	add_subdirectory(xface)
endif()


