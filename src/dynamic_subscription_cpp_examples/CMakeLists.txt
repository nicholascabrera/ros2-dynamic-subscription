cmake_minimum_required(VERSION 3.8)

project(dysub_cpp_examples)


if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
  )
endif()


find_package(ament_cmake REQUIRED)

find_package(rclcpp REQUIRED)

find_package(dysub_cpp REQUIRED)

find_package(sensor_msgs REQUIRED)

find_package(std_msgs REQUIRED)


add_executable(
  image_subscription_example
  src/image_subscription_example.cpp
)

add_executable(
  string_all_topics_subscription
  src/string_all_topics_subscription.cpp
)

add_executable(
  multi_robot_monitor
  src/multi_robot_monitor.cpp
)

add_executable(
  random_robot_publisher
  src/random_robot_publisher.cpp
)

ament_target_dependencies(random_robot_publisher
  rclcpp
  std_msgs
)

ament_target_dependencies(
  image_subscription_example
  rclcpp
  dysub_cpp
  sensor_msgs
)

ament_target_dependencies(
  string_all_topics_subscription
  rclcpp
  dysub_cpp
  std_msgs
)

ament_target_dependencies(
  multi_robot_monitor
  rclcpp
  dysub_cpp
  std_msgs
)

install(
  TARGETS
    random_robot_publisher
    image_subscription_example
    string_all_topics_subscription
    multi_robot_monitor
  DESTINATION lib/${PROJECT_NAME}
)

enable_testing()

add_test(
  NAME multi_robot_integration
  COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/test/integration_test.sh
)

ament_package()