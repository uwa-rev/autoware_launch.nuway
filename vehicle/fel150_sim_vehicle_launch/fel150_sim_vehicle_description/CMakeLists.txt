cmake_minimum_required(VERSION 3.5)
project(fel150_sim_vehicle_description)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
  set(CMAKE_CXX_EXTENSIONS OFF)
endif()
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

find_package(ament_cmake_auto REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(autoware_vehicle_msgs REQUIRED)

ament_auto_find_build_dependencies()

ament_auto_add_executable(joint_publisher
  src/joint_publisher.cpp
)

ament_auto_package(INSTALL_TO_SHARE
  meshes
  urdf
  config
)
