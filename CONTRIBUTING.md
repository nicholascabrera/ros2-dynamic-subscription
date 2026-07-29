# Contributing to `dysub`

Thank you for your interest in contributing to `dysub`.

`dysub` is a small ROS2 utility library focused on one problem: dynamically
discovering and subscribing to topics using message type and topic name
patterns.

The goal of this project is to remain lightweight, stable, and easy to use.
Contributions should generally improve correctness, reliability, documentation,
or developer experience without significantly expanding the scope of the library.

## Before Contributing

Before opening an issue or pull request:

1. Search existing issues and discussions.
2. Ensure the issue cannot be solved through existing ROS2 functionality.
3. Consider whether the proposed change fits the narrow scope of `dysub`.

Large feature additions or changes that significantly increase complexity may not
be accepted.

## Development Setup

`dysub` is developed using ROS2 Humble and Jazzy.

Install dependencies:

```bash
rosdep install --from-paths src --ignore-src -y
```

Build:
`colcon build --symlink-install`

Run tests:
```
colcon test
colcon test-result --verbose
Code Style
```

## Code Style
C++ code should:

- Follow the provided .clang-format
- Pass clang-format
- Avoid unnecessary complexity
- Prefer existing ROS2 patterns

Before submitting:
```
clang-format -i <files>
```

## Pull Requests
Pull requests should:

- Describe what problem is being solved
- Include tests for new behavior or bug fixes
- Keep changes focused
- Avoid unrelated refactoring

A good pull request is:

- Small
- Easy to review
- Covered by tests
- Reporting Bugs

When reporting a bug, include:

- ROS2 distribution
- Operating system
- Compiler version
- Steps to reproduce
- Expected behavior
- Actual behavior
- Relevant logs


## Adding Features
Feature requests are welcome, but `dysub` intentionally avoids becoming a
general-purpose ROS2 introspection framework.

Before implementing a new feature, please open an issue describing:
- The problem being solved
- Why existing functionality is insufficient
- How the change maintains the simplicity of the library

Thank you for helping improve `dysub`.