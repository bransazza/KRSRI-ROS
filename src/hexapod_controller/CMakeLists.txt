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

# ===================================================
# 2. EXECUTABLE 1: Node FSM Utama (Atau FSM Grab Test)
# ===================================================
add_executable(fsm_node 
  src/fsm.cpp
  src/pid.cpp
)
ament_target_dependencies(fsm_node rclcpp msgs)

# ===================================================
# 3. EXECUTABLE 2: Node Test Wall PID (BARU)
# ===================================================
add_executable(wall_pid_test_node 
  src/wall_pid_test_node.cpp   # Sesuaikan jika nama file .cpp kamu berbeda
  src/pid.cpp             # Wajib ikut di-build karena node ini pakai fungsi PID
)
ament_target_dependencies(wall_pid_test_node rclcpp msgs)


# ===================================================
# 4. INSTALL TARGETS (Agar bisa di-run lewat terminal)
# ===================================================
install(TARGETS
  fsm_node
  wall_pid_test_node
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