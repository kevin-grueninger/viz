
##-------------------------- Search other entries (CONFIG) ------------------------##
# unset (CMAKE_MODULE_PATH)
# find_package (dlib QUIET CONFIG)

# CheckFoundVars (dlib)



##-------------------------- Try Package Managers (e.g. pkg-config) ---------------##
# pkg_check_modules (dlib QUIET dlib)

# CheckFoundVars (dlib)



##-------------------------- Compile from source ----------------------------------##
set (dlib_PREFERRED_VERSION
   "v${dlib_FIND_VERSION_MAJOR}.${dlib_FIND_VERSION_MINOR}"
   CACHE STRING "Preferred version for dlib when using local instance"
)

# Initialize submodule
CloneSubmodule ("https://github.com/davisking/dlib.git" "${dlib_PREFERRED_VERSION}" 3rdParty/dlib)

# Manipulate
set (CMAKE_POSITION_INDEPENDENT_CODE ON)

# Add Project
add_subdirectory (3rdParty/dlib EXCLUDE_FROM_ALL)

# Set Variables
set (dlib_FOUND true)
set (dlib_VERSION ${dlib_VERSION})
set (dlib_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/3rdParty/dlib")
set (dlib_INCLUDE_DIRS ${dlib_INCLUDE_DIR})
set (dlib_LIBRARIES dlib)
set (dlib_LIBRARY ${dlib_LIBRARIES})
