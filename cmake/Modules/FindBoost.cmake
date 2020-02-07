
##-------------------------- Search other entries (CONFIG) ------------------------##
# set (Boost_COMPILER "-vc142")
set (programfilesx86 "ProgramFiles(x86)")
file (GLOB Boost_FOLDERS
    "$ENV{programfiles}/Boost/lib64*/cmake"
    "$ENV{${programfilesx86}}/Microsoft SDKs/Boost/lib64*/cmake"
)
find_package (Boost QUIET
   PATHS
      "${CMAKE_CURRENT_SOURCE_DIR}/3rdParty/Boost"
      "${CMAKE_CURRENT_SOURCE_DIR}/3rdParty/Boost/build"
      "${CMAKE_CURRENT_SOURCE_DIR}/3rdParty/Boost/share/Boost"
      "$ENV{programfiles}/Boost"
      "$ENV{programfiles}/Boost/build"
      "$ENV{programfiles}/Boost/share/Boost"
      "$ENV{${programfilesx86}}/Microsoft SDKs/Boost"
      ${Boost_FOLDERS}
      "/opt/Boost/share/Boost"
      "/opt/Boost/master/share/Boost"
      "/usr/local/Boost/share/Boost"
)

message (STATUS "Boost_INCLUDE_DIR: ${Boost_INCLUDE_DIR}")
message (STATUS "Boost_INCLUDE_DIRS: ${Boost_INCLUDE_DIRS}")

CheckFoundVars (Boost)



##-------------------------- Search other entries (MODULE) ------------------------##
list (REMOVE_ITEM CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}")
find_package (Boost QUIET MODULE)
set (CMAKE_MODULE_PATH "${_CMAKE_MODULE_PATH}")

CheckFoundVars (Boost)



##-------------------------- Try Package Managers (e.g. pkg-config) ---------------##
pkg_check_modules (Boost QUIET boost)

CheckFoundVars (Boost)



##-------------------------- Compile from source ----------------------------------##
set (Boost_PREFERRED_VERSION
   "${Boost_FIND_VERSION_MAJOR}.${Boost_FIND_VERSION_MINOR}.${Boost_FIND_VERSION_PATCH}"
   CACHE STRING "Preferred version for Boost when using local instance"
)

# if (Boost_PREFERRED_VERSION)
#    # Initialize submodule
#    CloneSubmodule ("https://github.com/Boost/Boost.git" "${Boost_PREFERRED_VERSION}" 3rdParty/Boost)
#
#    # Add Project
#    add_subdirectory (3rdParty/Boost)
# endif ()
