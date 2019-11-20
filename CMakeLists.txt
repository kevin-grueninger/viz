project(viz)
cmake_minimum_required( VERSION 3.10 )

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

set(SRC
    src/main.cpp
	src/xread.cpp
	src/dbuf.cpp
	src/read.cpp
)

set(HEADER
	"include/xread.h"
)

set(SSI_HEADER
	include/stream_tracker.h
)

set(SSI_SRC
	src/stream_tracker.cpp
)

include_directories( ${PROJECT_SOURCE_DIR}/include)
include_directories(SYSTEM ${PROJECT_SOURCE_DIR}/extern/OpenCV)
include_directories(SYSTEM ${PROJECT_SOURCE_DIR}/extern/dlib/include)

#set(OpenCV_DIR ${PROJECT_SOURCE_DIR}/extern/opencv/build CACHE PATH "OpenCV directory")
set(OpenCV_DIR C:/Users/thoraxe/Projekttest/OpenCV/install CACHE PATH "OpenCV directory")
find_package(OpenCV REQUIRED) #PATHS ${PROJECT_SOURCE_DIR}/extern/opencv/build)
add_library (OpenCV INTERFACE)
target_link_libraries(OpenCV INTERFACE ${OpenCV_LIBS})
target_include_directories(OpenCV INTERFACE ${OpenCV_INCLUDE_DIRS})
link_directories(${OpenCV_LIBS_DIRS})

find_package(dlib REQUIRED PATHS ${PROJECT_SOURCE_DIR}/extern/dlib/lib/cmake)

# include_directories(${OpenCV_INCLUDE_DIRS})

# link_directories(${OpenCV_LIBS_DIRS})
# link_libraries(${PROJECT_SOURCE_DIR}/extern/dlib/lib/dlib.lib)
# link_directories(${PROJECT_SOURCE_DIR}/extern/opencv/x64/vc16/lib)

add_executable( ${PROJECT_NAME} ${SRC} ${HEADER})
add_library(ssidlib SHARED ${SSI_SRC} ${SSI_HEADER})

target_link_libraries(${PROJECT_NAME} PRIVATE OpenCV dlib::dlib)
target_link_libraries(ssidlib PRIVATE OpenCV dlib::dlib)

set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /MD")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MDd")