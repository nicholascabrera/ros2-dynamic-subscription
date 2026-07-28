FROM ros:jazzy-ros-base

ENV DEBIAN_FRONTEND=noninteractive

RUN apt update && apt install -y \
    build-essential \
    cmake \
    ninja-build \
    gdb \
    clang \
    clang-format \
    clang-tidy \
    python3-pip \
    python3-colcon-common-extensions \
    python3-rosdep \
    git \
    wget \
    curl \
    vim \
    nano \
    && rm -rf /var/lib/apt/lists/*

RUN rosdep init || true

WORKDIR /workspace

CMD ["bash"]

RUN echo "source /opt/ros/jazzy/setup.bash" >> /root/.bashrc
