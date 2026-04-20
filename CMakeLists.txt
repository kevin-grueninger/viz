cmake_minimum_required(VERSION 3.27)
project(viz VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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
list (APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/Modules")
include (cmake/FindHelpers.cmake)


######PYTHON

# set(Python_FOUND "" CACHE BOOL "")
# set(Python_COMPILER "" CACHE PATH "")
# set(Python_INCLUDE_DIRS "" CACHE PATHS "")
# set(Python_LIBRARIES "" CACHE STRINGS "")
# set(PYTHON_LIBRARY_DIRS "" CACHE PATHS "")
# set(Python_NumPy_FOUND "" CACHE BOOL "")
# set(Python_NumPy_INCLUDE_DIRS "" CACHE PATHS "")


set (Python_USE_STATIC_LIBS On)
find_package(Python3 3.6 EXACT MODULE REQUIRED COMPONENTS Interpreter Development NumPy )

message(" --- VIZ NumPy FOUND: " ${Python3_NumPy_FOUND})
message(" --- VIZ NumPy: " ${Python3_INCLUDE_DIRS} ${Python3_NumPy_INCLUDE_DIRS})

############


# list(APPEND CMAKE_PREFIX_PATH "F:/CodeRepo/boost_1_70_0")
# set(BOOST_ROOT "F:/CodeRepo/boost_1_71_0_msvc142" "F:/CodeRepo/boost_1_71_0")
# set(BOOST_LIBRARYDIR "C:/Boost/lib")
# set(BOOST_INCLUDEDIR  "F:/CodeRepo/boost_1_70_0/boost")
#set(Boost_USE_STATIC_LIBS  On)
set(Boost_USE_MULTITHREADED ON)
#set(BOOST_PYTHON_STATIC_LIB On)
# set(Boost_USE_STATIC_RUNTIME On)
#Boost.NumPy deprecated, included in Boost.Python
add_package(Boost REQUIRED COMPONENTS python36 numpy36)

include_directories( ${PROJECT_SOURCE_DIR}/include)
include_directories(SYSTEM ${PROJECT_SOURCE_DIR}/3rdParty/OpenCV)
include_directories(SYSTEM ${PROJECT_SOURCE_DIR}/3rdParty/dlib/include)

#set(OpenCV_DIR ${PROJECT_SOURCE_DIR}/3rdParty/opencv/build CACHE PATH "OpenCV directory")
set(OpenCV_DIR C:/Users/thoraxe/Projekttest/OpenCV/install CACHE PATH "OpenCV directory")
add_package(OpenCV REQUIRED PATHS ${PROJECT_SOURCE_DIR}/3rdParty/opencv ${PROJECT_SOURCE_DIR}/../opencv_install)
# add_library (OpenCV INTERFACE)
# target_link_libraries(OpenCV INTERFACE ${OpenCV_LIBS})
# target_include_directories(OpenCV INTERFACE ${OpenCV_INCLUDE_DIRS})
# link_directories(${OpenCV_LIBS_DIRS})

add_package(dlib REQUIRED PATH "F:/CodeRepo/Bachelor/dlib_install")

# include_directories(${OpenCV_INCLUDE_DIRS})

# link_directories(${OpenCV_LIBS_DIRS})
# link_libraries(${PROJECT_SOURCE_DIR}/3rdParty/dlib/lib/dlib.lib)
# link_directories(${PROJECT_SOURCE_DIR}/3rdParty/opencv/x64/vc16/lib)

add_executable( ${PROJECT_NAME} ${SRC} ${HEADER})
add_library(ssidlib SHARED ${SSI_SRC} ${SSI_HEADER})
add_library(vizshared SHARED ${SHARED_SRC} ${SHARED_HEADER})
add_subdirectory(xface)


target_link_libraries(${PROJECT_NAME} PRIVATE OpenCV dlib::dlib)
target_link_libraries(ssidlib PRIVATE OpenCV dlib::dlib xface)
target_link_libraries(vizshared PRIVATE OpenCV dlib::dlib ${PYTHON_LIBRARY} ${Boost_LIBRARIES})

target_include_directories(vizshared SYSTEM PRIVATE ${Boost_INCLUDE_DIR})
target_include_directories(vizshared SYSTEM PRIVATE ${PYTHON_INCLUDE_DIR})
target_link_libraries(vizshared PRIVATE "F:/CodeRepo/boost_1_70_0/bin.v2/libs/python/build/msvc-14.2/release/address-model-64/link-static/python-3.6/threading-multi/libboost_python36-vc142-mt-x64-1_70.lib")

set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /MD")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MDd")


# add_custom_command(vizshared ${PROJECT_NAME} POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy
#         ${CMAKE_CURRENT_BINARY_DIR}/${CAMKE_NAME}
#         ${CMAKE_CURRENT_BINARY_DIR}/res)

set_target_properties(vizshared PROPERTIES OUTPUT_NAME "viz")
set_target_properties(vizshared PROPERTIES SUFFIX ".pyd")


