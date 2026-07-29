cmake_minimum_required(VERSION 3.8)

project(dysub_cpp)


if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
  )
endif()


find_package(ament_cmake REQUIRED)

find_package(rclcpp REQUIRED)

find_package(dysub_core REQUIRED)


add_library(
  dysub_cpp
  src/dysub.cpp
)


target_include_directories(
  dysub_cpp
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)


ament_target_dependencies(
  dysub_cpp
  rclcpp
  dysub_core
)


target_compile_features(
  dysub_cpp
  PUBLIC
    cxx_std_17
)


install(
  DIRECTORY include/
  DESTINATION include
)


install(
  TARGETS dysub_cpp
  EXPORT dysub_cppTargets
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)


ament_export_targets(
  dysub_cppTargets
)


ament_export_dependencies(
  rclcpp
  dysub_core
)


ament_package()