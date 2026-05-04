cmake_minimum_required(VERSION 3.8)
project(hexapod_controller)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Pastikan ament_cmake ada untuk build system ROS 2
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(msgs REQUIRED)

# 1. Daftarkan folder include agar file pid.hpp terbaca
include_directories(include)

# 2. Tambahkan src/pid.cpp ke dalam executable bersama src/fsm.cpp
add_executable(fsm_node 
  src/fsm.cpp
  src/pid.cpp
)

ament_target_dependencies(
  fsm_node
  rclcpp
  msgs
)

install(TARGETS
  fsm_node
  DESTINATION lib/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
endif()

ament_package()