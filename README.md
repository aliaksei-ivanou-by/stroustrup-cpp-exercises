# Stroustrup C++ Exercises

Personal exercises based on Bjarne Stroustrup's *Programming: Principles and Practice Using C++*, second edition.

## Contents

| Folder | Contents |
| --- | --- |
| [Tasks](Tasks/) | Exercises grouped by chapter |
| [Book](Book/) | Supporting files stored with the book exercises |
| [fltk](fltk/) | FLTK-related support files |
| [pics](pics/) | Images used by graphical exercises |

## Running an exercise

Choose one exercise at a time; the repository contains multiple independent programs and has no shared build target. For example, with GCC installed:

```sh
g++ -std=c++17 Tasks/Chapter_02/Task_02_01.cpp -o hello
./hello
```

Later exercises may require additional chapter support files. Graphical exercises use FLTK and require its headers and libraries to be configured for the chosen compiler. The console example above does not validate the graphical setup.

This repository preserves learning work. Individual examples are not presented as a production library or as current best-practice reference implementations.
