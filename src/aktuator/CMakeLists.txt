cmake_minimum_required(VERSION 3.8)
project(aktuator)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ===============================
# FIND DEPENDENCIES
# ===============================
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(msgs REQUIRED)
find_package(std_msgs REQUIRED)

# ===============================
# EXECUTABLE
# ===============================
add_executable(actuator_uart_node src/aktuator.cpp)

ament_target_dependencies(
  actuator_uart_node
  rclcpp
  msgs
  std_msgs
)

target_link_libraries(actuator_uart_node serial)

install(TARGETS
  actuator_uart_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()