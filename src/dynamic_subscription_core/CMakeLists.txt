cmake_minimum_required(VERSION 3.22)

project(dysub_core)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(ament_cmake REQUIRED)

find_package(rclcpp REQUIRED)

find_package(rosidl_runtime_cpp REQUIRED)


add_library(
    dysub_core
    SHARED

    src/dysub.cpp
)


target_include_directories(
    dysub_core

    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)


ament_target_dependencies(
    dysub_core

    rclcpp
    rosidl_runtime_cpp
)


install(
    DIRECTORY include/
    DESTINATION include
)


install(
    TARGETS dysub_core
    EXPORT dysub_core_targets

    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)


ament_export_targets(
    dysub_core_targets
    HAS_LIBRARY_TARGET
)


ament_export_dependencies(
    rclcpp
    rosidl_runtime_cpp
)


if(BUILD_TESTING)

    find_package(ament_lint_auto REQUIRED)

    ament_lint_auto_find_test_dependencies()

endif()


ament_package()