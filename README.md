# Donut

A spinning ASCII donut that runs on the terminal, implemented in C++
![Donut](screenshots/donut.png)

## Requirements

* [CMake 3.20+](https://cmake.org)

# Getting Started

### Command line arguments

* `-w=` to set the width of the viewport; 0 sets it to terminal width; default is 60 (e.g. -w=80)
* `-h=` to set the height of the viewport; 0 sets it to terminal height; default is 30 (e.g. -h=40)
* `-fps=` to set the target FPS of the application; 0 removes FPS cap; default is 30 (e.g. -fps=60)
* `-shd=` (y/n) to enable/disable complex shading; default is on (e.g. -shd=n)
* `-brd=` (y/n) to enable/disable borders; default is on (e.g. -brd=n)

## Building

1. Clone the repository using `git clone --recursive https://github.com/VergilSparda114514/donut.git`
2. Run `cmake` to generate Makefiles
3. Run `make` to build the project

### 3rd party libraries

* [FTXUI](https://github.com/ArthurSonzogni/FTXUI)
* [glm](https://github.com/g-truc/glm)

