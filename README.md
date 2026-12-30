# Stroustrup C++ Exercises

[![Build and test](https://github.com/aliaksei-ivanou-by/stroustrup-cpp-exercises/actions/workflows/ci.yml/badge.svg)](https://github.com/aliaksei-ivanou-by/stroustrup-cpp-exercises/actions/workflows/ci.yml)

Personal solutions to exercises from Bjarne Stroustrup's *Programming: Principles and Practice Using C++*, second edition.

[Chapter index](#chapter-index) · [Build and test](#build-and-test) · [Security policy](SECURITY.md)

[Tasks](Tasks/) contains 310 console programs and 81 FLTK programs. Five additional
examples demonstrate compiler errors. The [build manifest](cmake/Tasks.cmake)
also lists supporting source files and exercises without a standalone entry point.
[Book](Book/) is a separate collection of notes, partial listings and examples
outside the build. [fltk/files](fltk/files/) contains the graphics support code.
[pics](pics/) contains image assets.

## Start with one exercise

Use CMake 3.20+, a C++17 and C11 toolchain, Ninja and Python 3.9+.
On Windows use a Visual Studio x64 Developer PowerShell with Desktop development
with C++ installed. On Ubuntu install `build-essential cmake ninja-build python3`.

```sh
cmake -S . -B build-first -G Ninja -DCHAPTERS=02
cmake --build build-first --target task_02_01
ctest --test-dir build-first --output-on-failure --no-tests=error
```

Run `./build-first/task_02_01` on Linux or `.\build-first\task_02_01.exe` on Windows.

```text
Hello, programming!
Here we go!
```

Target names follow the lowercase source stem with hyphens replaced by underscores.
For example, build `task_08_00_01_use` to see separate compilation and
`task_18_10_2` to check a line for symmetry. Use `"-DCHAPTERS=08;18"` to select
both chapters. Use a fresh build directory when changing the selection.

## Build and test

The default configuration builds all console exercises. Use `-DBUILD_TESTING=OFF`
to build without Python. Tests use the Python standard library.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure --no-tests=error --parallel 4
```

### Graphics and sanitizer checks on Ubuntu

```sh
sudo apt install libfltk1.3-dev libx11-dev xvfb xauth
cmake -S . -B build-gui -G Ninja -DCMAKE_BUILD_TYPE=Debug -DBUILD_GRAPHICS=ON -DENABLE_SANITIZERS=ON
cmake --build build-gui --parallel 4
xvfb-run -a ctest --test-dir build-gui --output-on-failure --no-tests=error --parallel 4
```

With a graphical desktop, run `./build-gui/graph_demo` to open a sample window.
Some tasks expect data files in their working directory. Check the source first
and use copies of input files in a disposable directory. Interactive programs can
wait for input or write output files.

## Chapter index

[Windows CI](.github/workflows/ci.yml) builds the console programs and runs
29 checks. Linux CI adds FLTK, three more compiler diagnostics and two window
startup and shutdown checks, for 34 checks. AddressSanitizer and UndefinedBehaviorSanitizer
cover the 27 console programs listed in [Checks.cmake](tests/Checks.cmake).
The two GUI checks open and close the support demo and [exercise 25.00.02](Tasks/Chapter_25/Task_25_00_02.cpp).
The table counts runnable targets separately from the programs whose output
or exit behavior is tested. Most programs receive build coverage only.

| Chapter | Console | FLTK | Console behavior tests | Expected compiler errors |
| --- | ---: | ---: | ---: | ---: |
| [02](Tasks/Chapter_02/) | 1 | 0 | 1 | 0 |
| [03](Tasks/Chapter_03/) | 14 | 0 | 5 | 1 |
| [04](Tasks/Chapter_04/) | 28 | 0 | 2 | 0 |
| [05](Tasks/Chapter_05/) | 17 | 0 | 0 | 1 |
| [06](Tasks/Chapter_06/) | 8 | 0 | 0 | 0 |
| [07](Tasks/Chapter_07/) | 2 | 0 | 0 | 0 |
| [08](Tasks/Chapter_08/) | 16 | 0 | 1 | 0 |
| [09](Tasks/Chapter_09/) | 18 | 0 | 1 | 0 |
| [10](Tasks/Chapter_10/) | 13 | 0 | 0 | 0 |
| [11](Tasks/Chapter_11/) | 20 | 0 | 1 | 0 |
| [12](Tasks/Chapter_12/) | 0 | 17 | 0 | 0 |
| [13](Tasks/Chapter_13/) | 0 | 20 | 0 | 0 |
| [14](Tasks/Chapter_14/) | 8 | 14 | 0 | 2 |
| [15](Tasks/Chapter_15/) | 2 | 10 | 0 | 0 |
| [16](Tasks/Chapter_16/) | 0 | 11 | 0 | 0 |
| [17](Tasks/Chapter_17/) | 18 | 0 | 2 | 0 |
| [18](Tasks/Chapter_18/) | 24 | 0 | 5 | 0 |
| [19](Tasks/Chapter_19/) | 18 | 2 | 1 | 0 |
| [20](Tasks/Chapter_20/) | 22 | 0 | 0 | 0 |
| [21](Tasks/Chapter_21/) | 13 | 3 | 0 | 0 |
| [22](Tasks/Chapter_22/) | 0 | 2 | 0 | 0 |
| [23](Tasks/Chapter_23/) | 18 | 0 | 0 | 0 |
| [24](Tasks/Chapter_24/) | 10 | 0 | 1 | 0 |
| [25](Tasks/Chapter_25/) | 17 | 1 | 1 | 1 |
| [26](Tasks/Chapter_26/) | 6 | 1 | 0 | 0 |
| [27](Tasks/Chapter_27/) | 17 | 0 | 6 | 0 |
| **Total** | **310** | **81** | **27** | **5** |

## Compiler diagnostics

The five `reject` cases are excluded from the ordinary build. CTest invokes the
compiler and [checks the diagnostic](tests/reject.py). An unrelated build
failure or an unexpected successful compilation fails the test.

| Exercise | Concept |
| --- | --- |
| [03.03](Tasks/Chapter_03/Task_03_03.cpp) | A keyword cannot be a variable name. |
| [05.00.01](Tasks/Chapter_05/Task_05_00_01.cpp) | Calls with missing arguments. |
| [14.02](Tasks/Chapter_14/Task_14_02.cpp) | Copying a shape with a deleted copy constructor. |
| [14.03](Tasks/Chapter_14/Task_14_03.cpp) | Calling a protected constructor. |
| [25.17](Tasks/Chapter_25/Task_25_17_Array_ref.cpp) | Incompatible element types in a vector. |

## Adding an exercise

Register the entry point and any implementation files together in
[Tasks.cmake](cmake/Tasks.cmake). Configuration checks every C and C++ source
under `Tasks/` against the manifest. For a deterministic console example, add
its ID to [Checks.cmake](tests/Checks.cmake) and an input and expected output to
[examples.py](tests/examples.py). Update the chapter counts when changing coverage.
