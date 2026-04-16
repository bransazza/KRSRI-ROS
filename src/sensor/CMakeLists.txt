cmake_minimum_required(VERSION 3.8)
project(hexapod_sensor)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ===============================
# FIND DEPENDENCIES
# ===============================
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(msgs REQUIRED)

# ===============================
# EXECUTABLE
# ===============================
add_executable(sensor_uart_node src/allsensor.cpp)

ament_target_dependencies(
  sensor_uart_node
  rclcpp
  msgs
)

# library serial (LibSerial)
target_link_libraries(sensor_uart_node serial)

# ===============================
# INSTALL
# ===============================
install(TARGETS
  sensor_uart_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()