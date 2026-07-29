cmake_minimum_required(VERSION 3.22)

project(dynamic_subscription_core_tests)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(ament_cmake REQUIRED)

find_package(rclcpp REQUIRED)

find_package(std_msgs REQUIRED)

find_package(dysub_core REQUIRED)

find_package(ament_cmake_gtest REQUIRED)

file(GLOB TEST_SOURCES
    test/*.cpp
)

ament_add_gtest(
    dynamic_subscription_core_tests
    ${TEST_SOURCES}
)


ament_target_dependencies(
    dynamic_subscription_core_tests

    rclcpp
    std_msgs
    dysub_core
)

include(GoogleTest)

gtest_discover_tests(
    dynamic_subscription_core_tests
)

ament_package()