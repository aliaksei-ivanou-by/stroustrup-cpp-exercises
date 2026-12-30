# Security policy

## Supported code

Fixes target the current master branch. This is a learning archive. Some exercises
intentionally illustrate errors, and the Book directory includes partial listings.
Keep the examples separate from production code.

## Private reporting

[Report a vulnerability privately](https://github.com/aliaksei-ivanou-by/stroustrup-cpp-exercises/security/advisories/new).
Include the commit, chapter, file or CMake target, platform, compiler and a small
synthetic input. Describe the impact and expected behavior. Keep sensitive
information out of public issues, logs and pull requests.

## Running examples

Read the exercise before running it. Use a disposable working directory for
examples that write files and avoid untrusted inputs. Some programs are
interactive, allocate substantial memory or deliberately demonstrate invalid
operations. The tests use a limited set of inputs. Building an exercise does
not verify its behavior on other inputs.

Review workflow changes and pinned action updates before merging. See the
[build and test instructions](README.md#build-and-test).
