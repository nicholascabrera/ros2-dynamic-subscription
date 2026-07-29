#!/bin/bash

set -e

source /opt/ros/humble/setup.bash
source install/setup.bash


ros2 run dysub_cpp_examples random_robot_publisher \
    > publisher.log 2>&1 &

PUB_PID=$!


sleep 3


timeout 10 \
ros2 run dysub_cpp_examples multi_robot_monitor \
    > monitor.log 2>&1 || true


kill $PUB_PID || true


grep "Robot" monitor.log