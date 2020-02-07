
if (COMMAND CreatePackageLibrary)
   return ()
endif ()

## Initialize Package Managers (e.g. pkg-config)
find_package (PkgConfig QUIET)

if (NOT PkgConfig_FOUND)
   function (pkg_check_modules)
   endfunction ()
endif ()



##---------------------------Function CloneSubmodule-------------------------------##
function (CloneSubmodule url branch path)
   if (NOT IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/${path}")
      cmake_parse_arguments (PARSE_ARGV 4 fhsub "RECURSIVE;MERCURIAL" "" "")

      set (fhsub_COMMAND "git;clone")
      unset (fhsub_ARGS)

      if (fhsub_RECURSIVE)
         list (APPEND fhsub_ARGS --recurse-submodules)
      endif ()

      if (fhsub_MERCURIAL)
         set (fhsub_COMMAND "hg;clone")
      endif ()

      if (branch)
         list (APPEND fhsub_ARGS --branch=${branch})
      endif ()

      execute_process (
         COMMAND ${fhsub_COMMAND} ${fhsub_ARGS} -- "${url}" "${path}"
         #COMMAND bash -c "echo ${fhsub_COMMAND} ${fhsub_ARGS} -- \"${url}\" \"${path}\""
         WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
      )
   endif ()
endfunction ()



##---------------------------Function InitSubmodule--------------------------------##
function (InitSubmodule submodule)
   if (NOT EXISTS "${submodule}/.git")
      cmake_parse_arguments (PARSE_ARGV 2 fhsub "RECURSIVE" "" "")

      unset (fhsub_ARGS)

      if (fhsub_RECURSIVE)
         list (APPEND fhsub_ARGS --recursive)
      endif ()

      execute_process (
         COMMAND git submodule update --init ${fhsub_ARGS} -- "${submodule}"
         WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
      )
   endif ()
endfunction ()



##---------------------------Function DumpVars-------------------------------------##
macro (DumpVars)
   if (${ARGC})
      set (_variableNames ${ARGV})
   else ()
      # https://stackoverflow.com/questions/9298278/cmake-print-out-all-accessible-variables-in-a-script
      # get_cmake_property (_variableNames VARIABLES)
      get_property (_variableNames DIRECTORY PROPERTY VARIABLES)
      list (SORT _variableNames)
   endif ()

   message (STATUS "dumping variables:")
   foreach (_variableName ${_variableNames})
      string (REPLACE "\n" "\\n" _variableValue "${${_variableName}}")
      message ("${_variableName}=${_variableValue}")
   endforeach ()

   unset (_variableNames)
   unset (_variableName)
   unset (_variableValue)
endmacro ()



##---------------------------Function echo-----------------------------------------##
function (echo)
   list (JOIN ARGV " " _msg)
   message (STATUS "${_msg}")
endfunction ()



##---------------------------Function PreCheckFoundVars----------------------------##
macro (PreCheckFoundVars package)
   if (TARGET ${package})
      return ()
   # elseif (${package}_FOUND OR (${package}_INCLUDE_DIRS AND ${package}_LIBRARIES) )
   #    CreatePackageLibrary (${package})
   #    return ()
   else ()
      message (STATUS "--- Checking for package '${package}' ---")
   endif ()
endmacro ()



##---------------------------Function CheckFoundVars-------------------------------##
macro (CheckFoundVars package)
   if (${package}_FOUND)
      # PrintFoundVars (${package})
      # CreatePackageLibrary (${package})
      return ()
   endif ()
endmacro ()



##---------------------------Function PrintFoundVars-------------------------------##
function (PrintFoundVars package)
   if (${package}_FOUND AND NOT ${package}_FIND_QUIETLY)
      message (STATUS "  Found ${package} ${${package}_VERSION}")
      message (STATUS "   --> c   flags: ${${package}_C_FLAGS}")
      message (STATUS "   --> cxx flags: ${${package}_CXX_FLAGS}")
      message (STATUS "   --> includes : ${${package}_INCLUDE_DIRS}")
      message (STATUS "   --> libraries: ${${package}_LIBRARIES}")
      message (STATUS "   --> lib-dirs : ${${package}_LIBRARY_DIRS}")
   else ()
      message (SEND_ERROR  "  Not Found ${package}")
   endif ()
endfunction ()



##---------------------------Function NormalizeFoundVars---------------------------##
macro (NormalizeFoundVars package)
   string (TOUPPER ${package} PACKAGE)
   if (${package}_FOUND OR ${PACKAGE}_FOUND)
      # Upper-name to normal-name mapping
      if (${PACKAGE}_VERSION AND NOT ${package}_VERSION)
         set (${package}_VERSION ${${PACKAGE}_VERSION})
      endif ()
      if (${PACKAGE}_C_FLAGS AND NOT ${package}_C_FLAGS)
         set (${package}_C_FLAGS ${${PACKAGE}_C_FLAGS})
      endif ()
      if (${PACKAGE}_CXX_FLAGS AND NOT ${package}_CXX_FLAGS)
         set (${package}_CXX_FLAGS ${${PACKAGE}_CXX_FLAGS})
      endif ()
      if (${PACKAGE}_INCLUDE_DIR AND NOT ${package}_INCLUDE_DIR)
         set (${package}_INCLUDE_DIR ${${PACKAGE}_INCLUDE_DIR})
      endif ()
      if (${PACKAGE}_INCLUDE_DIRS AND NOT ${package}_INCLUDE_DIRS)
         set (${package}_INCLUDE_DIRS ${${PACKAGE}_INCLUDE_DIRS})
      endif ()
      if (${PACKAGE}_LIBRARY_DIRS AND NOT ${package}_LIBRARY_DIRS)
         set (${package}_LIBRARY_DIRS ${${PACKAGE}_LIBRARY_DIRS})
      endif ()
      if (${PACKAGE}_LIBRARY AND NOT ${package}_LIBRARY)
         set (${package}_LIBRARY ${${PACKAGE}_LIBRARY})
      endif ()
      if (${PACKAGE}_LIBS AND NOT ${package}_LIBS)
         set (${package}_LIBS ${${PACKAGE}_LIBS})
      endif ()
      if (${PACKAGE}_LIBRARIES AND NOT ${package}_LIBRARIES)
         set (${package}_LIBRARIES ${${PACKAGE}_LIBRARIES})
      endif ()
      # Resolve the singular forms into plural (and vice versa)
      if (${package}_INCLUDE_DIR AND NOT ${package}_INCLUDE_DIRS)
         set (${package}_INCLUDE_DIRS ${${package}_INCLUDE_DIR})
      endif ()
      if (${package}_INCLUDE_DIRS AND NOT ${package}_INCLUDE_DIR)
         set (${package}_INCLUDE_DIR ${${package}_INCLUDE_DIRS})
      endif ()
      if (${package}_LIBRARY AND NOT ${package}_LIBRARIES)
         set (${package}_LIBRARIES ${${package}_LIBRARY})
      endif ()
      if (${package}_LIBS AND NOT ${package}_LIBRARIES)
         set (${package}_LIBRARIES ${${package}_LIBS})
      endif ()
      if (${package}_LIBRARIES AND NOT ${package}_LIBS)
         set (${package}_LIBS ${${package}_LIBRARIES})
      endif ()
      if (${package}_LIBRARIES AND NOT ${package}_LIBRARY)
         set (${package}_LIBRARY ${${package}_LIBRARIES})
      endif ()
   endif ()
endmacro ()



##---------------------------Function CreatePackageLibrary-------------------------##
function (CreatePackageLibrary package)
   if (${package}_FOUND AND NOT TARGET ${package})
      add_library (${package} INTERFACE)

      #TODO compare cmake version instead of 'if (COMMAND ...'
      #TODO bind libraries as source files (for IDE) + e.g. ${package}_SOURCE_FILES

      target_compile_options (${package} INTERFACE "$<$<COMPILE_LANGUAGE:C>:${${package}_C_FLAGS}>" "$<$<COMPILE_LANGUAGE:CXX>:${${package}_CXX_FLAGS}>")
      #FIXME ${package}_LDFLAGS is not supported by all modules
      target_link_libraries (${package} INTERFACE ${${package}_C_FLAGS} ${${package}_CXX_FLAGS})

      # if (COMMAND target_link_directories)
         list (TRANSFORM ${package}_LIBRARIES PREPEND "-l" REGEX "^${package}$")
         target_link_libraries (${package} INTERFACE ${${package}_LIBRARIES})
      # else ()
      #    unset (_TMP)
      #    foreach (_LIB ${${package}_LIBRARIES})
      #       list (APPEND _TMP -l${_LIB})
      #    endforeach ()
      #    target_link_libraries (${package} INTERFACE ${_TMP})
      # endif ()

      target_include_directories (${package} SYSTEM INTERFACE "$<BUILD_INTERFACE:${${package}_INCLUDE_DIRS}>")

      if (COMMAND target_link_directories)
         target_link_directories (${package} INTERFACE ${${package}_LIBRARY_DIRS})
      elseif (${package}_LIBRARY_DIRS)
         unset (_TMP)
         foreach (_DIR ${${package}_LIBRARY_DIRS})
            list (APPEND _TMP -L${_DIR})   #FIXME check for MSVC
         endforeach ()
         target_link_libraries (${package} INTERFACE ${_TMP})
      endif ()
   endif ()
endfunction ()



##---------------------------Function SetVersionNumber-----------------------------##
function (SetVersionNumber PREFIX VERSION)
   string (REPLACE "." ";" VERSION_LIST "${VERSION}")

   set (${PREFIX}_VERSION_MAJOR 0)
   set (${PREFIX}_VERSION_MINOR 0)
   set (${PREFIX}_VERSION_PATCH 0)
   set (${PREFIX}_VERSION_TWEAK 0)

   list (LENGTH VERSION_LIST   ${PREFIX}_VERSION_COUNT)

   if (${PREFIX}_VERSION_COUNT GREATER_EQUAL 1)
      list (GET VERSION_LIST 0 ${PREFIX}_VERSION_MAJOR)
   endif ()
   if (${PREFIX}_VERSION_COUNT GREATER_EQUAL 2)
      list (GET VERSION_LIST 1 ${PREFIX}_VERSION_MINOR)
   endif ()
   if (${PREFIX}FIND_PACKAGE_HANDLE_STANDARD_ARGS_VERSION_COUNT GREATER_EQUAL 3)
      list (GET VERSION_LIST 2 ${PREFIX}_VERSION_PATCH)
   endif ()
   if (${PREFIX}_VERSION_COUNT GREATER_EQUAL 4)
      list (GET VERSION_LIST 3 ${PREFIX}_VERSION_TWEAK)
   endif ()

   set (${PREFIX}_VERSION ${VERSION} PARENT_SCOPE)
   set (${PREFIX}_VERSION_MAJOR ${${PREFIX}_VERSION_MAJOR} PARENT_SCOPE)
   set (${PREFIX}_VERSION_MINOR ${${PREFIX}_VERSION_MINOR} PARENT_SCOPE)
   set (${PREFIX}_VERSION_PATCH ${${PREFIX}_VERSION_PATCH} PARENT_SCOPE)
   set (${PREFIX}_VERSION_TWEAK ${${PREFIX}_VERSION_TWEAK} PARENT_SCOPE)
   set (${PREFIX}_VERSION_COUNT ${${PREFIX}_VERSION_COUNT} PARENT_SCOPE)
endfunction ()



##---------------------------Function add_package----------------------------------##
macro (ADD_PACKAGE package)
   if (NOT TARGET ${package})
      message (STATUS "---------- Checking for package '${package}' ----------")

      set (_CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH}")   # Push module path

      find_package (${ARGV})

      set (CMAKE_MODULE_PATH "${_CMAKE_MODULE_PATH}")   # Pop module path
      unset (_CMAKE_MODULE_PATH)

      NormalizeFoundVars (${package})
      PrintFoundVars (${package})
      CreatePackageLibrary (${package})

   # elseif (${package}_FOUND OR (${package}_INCLUDE_DIRS AND ${package}_LIBRARIES) )
   #    CreatePackageLibrary (${package})
   endif ()
endmacro ()



##---------------------------Function add_package----------------------------------##
#macro (ADD_PACKAGE package)
#   PreCheckFoundVars (${package})
#
#   unset (ADD_PACKAGE_MODULE_FILE CACHE)
#   find_file (ADD_PACKAGE_MODULE_FILE "Find${package}.cmake" cmake/Modules
#      NO_DEFAULT_PATH NO_CMAKE_ENVIRONMENT_PATH NO_CMAKE_PATH
#      NO_SYSTEM_ENVIRONMENT_PATH NO_CMAKE_SYSTEM_PATH NO_CMAKE_FIND_ROOT_PATH
#   )
#
#   if (ADD_PACKAGE_MODULE_FILE)
#      set (_CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH}")   # Push module path
#      set (CMAKE_MODULE_PATH cmake/Modules)
#      find_package (${ARGV} MODULE)
#      set (CMAKE_MODULE_PATH "${_CMAKE_MODULE_PATH}")   # Pop module path
#
#      set (ADD_PACKAGE_options "EXACT;QUIET;REQUIRED;CONFIG;NO_MODULE;NO_POLICY_SCOPE;NO_DEFAULT_PATH;NO_PACKAGE_ROOT_PATH;NO_CMAKE_PATH;NO_CMAKE_ENVIRONMENT_PATH;NO_SYSTEM_ENVIRONMENT_PATH;NO_CMAKE_PACKAGE_REGISTRY;NO_CMAKE_BUILDS_PATH;NO_CMAKE_SYSTEM_PATH;NO_CMAKE_SYSTEM_PACKAGE_REGISTRY;CMAKE_FIND_ROOT_PATH_BOTH;ONLY_CMAKE_FIND_ROOT_PATH;NO_CMAKE_FIND_ROOT_PATH")
#      set (ADD_PACKAGE_multiValueArgs "COMPONENTS;OPTIONAL_COMPONENTS;NAMES;CONFIGS;HINTS;PATHS;PATH_SUFFIXES")
#      set (ADD_PACKAGE_allArgs "${ADD_PACKAGE_options};${ADD_PACKAGE_multiValueArgs}")
#
#      list (FIND ADD_PACKAGE_allArgs "${ARGV1}" startN)
#
#      if (startN EQUAL -1)
#         SetVersionNumber ("${package}_FIND" "${ARGV1}")
#         set (startN 2)
#      else ()
#         SetVersionNumber ("${package}_FIND" "")
#         set (startN 1)
#      endif ()
#
#      cmake_parse_arguments (
#         # PARSE_ARGV ${startN}
#         "${package}_FIND"
#         "${ADD_PACKAGE_options}"
#         ""
#         "${ADD_PACKAGE_multiValueArgs}"
#         ${ARGV}
#      )
#
#      #set (CMAKE_INCLUDE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake/Modules")
#      include ("${ADD_PACKAGE_MODULE_FILE}")
#   else ()
#      set (_CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH}")   # Push module path
#      find_package (${ARGV})
#      set (CMAKE_MODULE_PATH "${_CMAKE_MODULE_PATH}")   # Pop module path
#   endif ()
#
#   unset (ADD_PACKAGE_MODULE_FILE CACHE)
#   unset (_CMAKE_MODULE_PATH)
#
#   NormalizeFoundVars (${package})
#   PrintFoundVars (${package})
#   CreatePackageLibrary (${package})
#endmacro ()
