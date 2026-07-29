# dysub
This library provides dynamic ROS 2 subscriptions based on topic names and message types.

It allows developers to subscribe to topics discovered at runtime without manually managing ROS graph discovery, topic filtering, and subscription creation.

## Usage
This is a utility library meant to be used by ROS2 Humble and Jazzy developers to streamline the dynamic subscription process. In cases where the number of topics of a specific type or name will not be known at compile time, the developer must create this functionality themselves from scratch. The aim of this repository is to put this logic into one place for all developers to freely use, test, debug, and break such that we may all benefit.

### This is NOT:
A generic subscription or full-field introspection library. It's recommended to pair this library with another like `rosx_introspection` if the capabilities of both are required for your use case. The scope of this project is as narrow as possible to ensure that the library remains stable and lightweight. New features will be considered only if they preserve the lightweight design goal. My primary goal is maintaince, if bug fixes or enhancements are needed, please open an issue.

## Installation Instructions

### Dependencies

Supported distributions:

- ROS 2 Humble
- ROS 2 Jazzy

Install dependencies:

```bash
sudo apt update
sudo apt install python3-rosdep python3-colcon-common-extensions

sudo rosdep init
rosdep update
```

### Build
Clone the repository into your ROS2 workspace:
```bash
mkdir -p ~/ros2_ws/src
cd ~/ros2_ws/src

# HTTPS
git clone https://github.com/nicholascabrera/dysub.git
# SSH
git clone git@github.com:nicholascabrera/dysub.git
```

Build:
```bash
cd ~/ros2_ws

colcon build --symlink-install

# in a separate terminal
source install/setup.bash
```

Verify installation by running the examples.


## Example: Dynamically Monitoring An Unknown or Large Number of Robots

In this example we will run through why this is useful, how we can test this works, and then how you can run the full example yourself.

### The Problem

In many ROS 2 systems, the number of publishers and their topic names are not known when the software is written, or is large enough to be a waste of time subscribing to them all manually. For example, imagine building a fleet monitoring application. A robot operator may launch:

- 4 robots during one mission
- 6 robots during another mission
- 7 robots during a larger deployment

Each robot publishes status information:

```
/robot_1/status
/robot_2/status
/robot_3/status
```

A traditional ROS 2 subscriber requires the topic name and exact number of robots at compile time:

```cpp
node->create_subscription<std_msgs::msg::String>(
    "/robot_1/status",
    10,
    callback);

node->create_subscription<std_msgs::msg::String>(
    "/robot_2/status",
    10,
    callback);

// ... and so on
```

This works when the system is predictable or elements are static, but it becomes difficult when robots are dynamically added, removed, or renamed. To resolve this, a developer would normally need to manually:

- Query the ROS graph.
- Detect new topics.
- Check their message type.
- Create subscriptions.
- Track which topics are already subscribed to.
- Repeat this process continuously.

`dysub` exists to handle this pattern automatically. Instead of managing discovery logic yourself, you describe what you are interested in, and the library handles the rest, exactly like a normal subscription.

### The Solution
This example creates two nodes: `random_robot_publisher` and `multi_robot_monitor`. The publisher randomly creates between 4 and 7 robots. The monitor does not know how many robots exist, what their names are, or when they appear. It only knows that it wants status messages from any robot.

Thus, to achieve this, you would use this snippet:
```cpp
dynamic_ = std::make_shared<dysubcpp::dysub>(
    this
);

dynamic_->create_dynamic_subscription<std_msgs::msg::String>(
    "/robot_.*/status",
    10,
    std::bind(&CLASS::CALLBACK, this, _1));
```

The first step is creating a `dysub` instance, `dysub` attaches itself to the current ROS 2 node. The library uses this node to inspect the ROS graph, create subscriptions, and monitor for new matching topics. The second step is defining what messages you want, which you can do by passing `dysub` a regex pattern string. The call above contains three important pieces:
1. The message type (`std_msgs::msg::String`) - Only topics publishing this message type will be subscribed to. This keeps the subscription type-safe and works exactly like a normal ROS 2 subscription.
2. The topic pattern (`"/robot_.*/status"`) - This is a regular expression, it matches:

```
/robot_1/status
/robot_2/status
/robot_5/status
```

but not:

```
/camera/image
/sensor/status
```
3. The callback (`std::bind(&CLASS::CALLBACK, this, _1));`) - Every matching topic sends messages into the same callback. The application does not need separate subscriptions for each robot.

We can now test that this function works as expected. We create a publisher that randomly chooses a robot count, and creates publishers for them:

```cpp
robot_count_ = std::uniform_int_distribution<int>(4,7)(rng_);

for(int i = 1; i <= robot_count_; i++)
{
    auto topic = "/robot_" +
        std::to_string(i) +
        "/status";

    create_publisher<std_msgs::msg::String>(
        topic,
        10);
}
```

The important detail is that the publisher decides the topics and number of them at runtime. The monitor was already running and does not need to be rebuilt.

### Running The Example
Build the workspace:
```
colcon build --symlink-install
```

Then, in a separate terminal, source the workspace:
```
source install/setup.bash
```

Start the random robot simulator:
```
ros2 run dysub_cpp_examples random_robot_publisher
```

You should see something like this:
```
[INFO] [random_robot_publisher]:
Spawning 5 robots
```

The publisher will now create:
```
/robot_1/status
/robot_2/status
/robot_3/status
/robot_4/status

... and however many more are supposed to be generated
```

In another terminal, source the workspace and start the monitor:
```
source install/setup.bash
ros2 run dysub_cpp_examples multi_robot_monitor
```

And you should see something along these lines:
```
Robot 1 status: OK
Robot 2 status: OK
Robot 3 status: OK
Robot 4 status: OK
Robot 5 status: OK
```

Try stopping and restarting the publisher. Each time you do, a different number of robots may appear. The monitor continues working without any code changes.

This same pattern applies to many real ROS 2 systems: Monitoring a fleet of autonomous vehicles, subscribing to sensors discovered at runtime, creating diagnostics dashboards, recording data from unknown robot configurations, or building operator interfaces for dynamic systems. `dysub` turns runtime ROS graph discovery into a single subscription call. The application only describes what information it wants. `dysub` handles discovering where that information comes from.