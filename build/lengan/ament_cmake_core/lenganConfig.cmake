# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_lengan_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED lengan_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(lengan_FOUND FALSE)
  elseif(NOT lengan_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(lengan_FOUND FALSE)
  endif()
  return()
endif()
set(_lengan_CONFIG_INCLUDED TRUE)

# output package information
if(NOT lengan_FIND_QUIETLY)
  message(STATUS "Found lengan: 0.0.0 (${lengan_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'lengan' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT lengan_DEPRECATED_QUIET)
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(lengan_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${lengan_DIR}/${_extra}")
endforeach()
