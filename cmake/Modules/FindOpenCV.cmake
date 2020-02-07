
##-------------------------- Search other entries (CONFIG) ------------------------##
set (programfilesx86 "ProgramFiles(x86)")
find_package (OpenCV QUIET
   PATHS
      "${CMAKE_CURRENT_SOURCE_DIR}/3rdParty/OpenCV"
      "${CMAKE_CURRENT_SOURCE_DIR}/3rdParty/OpenCV/build"
      "${CMAKE_CURRENT_SOURCE_DIR}/3rdParty/OpenCV/share/OpenCV"
      "$ENV{programfiles}/OpenCV"
      "$ENV{programfiles}/OpenCV/build"
      "$ENV{programfiles}/OpenCV/share/OpenCV"
      "$ENV{${programfilesx86}}/Microsoft SDKs/OpenCV"
      "/opt/OpenCV/share/OpenCV"                # OpenCV 3
      "/opt/OpenCV/lib/cmake/opencv4"           # OpenCV 4
      "/opt/OpenCV/master/share/OpenCV"
      "/opt/OpenCV/master/lib/cmake/opencv4"
      "/usr/local/OpenCV/share/OpenCV"
      "/usr/local/OpenCV/lib/cmake/opencv4"
)

CheckFoundVars (OpenCV)



##-------------------------- Try Package Managers (e.g. pkg-config) ---------------##
pkg_check_modules (OpenCV QUIET opencv)

CheckFoundVars (OpenCV)



##-------------------------- Compile from source ----------------------------------##
set (OpenCV_PREFERRED_VERSION
   "${OpenCV_FIND_VERSION_MAJOR}.${OpenCV_FIND_VERSION_MINOR}.${OpenCV_FIND_VERSION_PATCH}"
   CACHE STRING "Preferred version for OpenCV when using local instance"
)

if (OpenCV_PREFERRED_VERSION)
   # Initialize submodule
   CloneSubmodule ("https://github.com/opencv/opencv.git" "${OpenCV_PREFERRED_VERSION}" 3rdParty/OpenCV)
   CloneSubmodule ("https://github.com/opencv/opencv_contrib.git" "${OpenCV_PREFERRED_VERSION}" 3rdParty/OpenCV/lib-up/opencv_contrib)

   # Set Properties
   set (OPENCV_EXTRA_MODULES_PATH "${CMAKE_CURRENT_SOURCE_DIR}/3rdParty/OpenCV/lib-up/opencv_contrib/modules")
   set (WITH_OPENGL ON)
   if (TARGET CUDA)
      set (WITH_CUDA ON)
   endif ()

   # Add Project
   add_subdirectory (3rdParty/OpenCV)
endif ()
