cmake_minimum_required(VERSION 3.8)
project(omnirobot_bringup)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(slam_toolbox REQUIRED)

add_executable(save_map_keyboard
  src/save_map_keyboard.cpp
)

ament_target_dependencies(save_map_keyboard
  rclcpp
  slam_toolbox
)

install(TARGETS
  save_map_keyboard

  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  launch
  config

  DESTINATION 
  share/${PROJECT_NAME}
)

ament_package()
