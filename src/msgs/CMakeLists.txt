cmake_minimum_required(VERSION 3.8)
project(msgs)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ===============================
# FIND DEPENDENCIES
# ===============================
find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(builtin_interfaces REQUIRED)  

# ===============================
# GENERATE MSG
# ===============================
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/Cmps.msg"
  "msg/Tof.msg"
  "msg/Wallpid.msg"
  "msg/Jalan.msg"
  "msg/Lengan.msg"
  "msg/Detection.msg"
  

  # kalau nanti pakai tipe bawaan (std_msgs dll)
  DEPENDENCIES builtin_interfaces
)

# ===============================
# EXPORT
# ===============================
ament_export_dependencies(rosidl_default_runtime)

ament_package()