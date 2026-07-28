#!/bin/bash
set -e

source /opt/ros/${ROS_DISTRO}/setup.bash

colcon build \
    --symlink-install \
    --cmake-args \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
