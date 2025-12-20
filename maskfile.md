# Maskfile

This is a [mask](https://github.com/jacobdeichert/mask) task runner file.

## clean

> Clean the build directory

```bash
rm -rf build
```

## build

> Build the C++ project with CMake using Ninja

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

## run

> Run the C++ project

```bash
$MASK build
./build/tic-tac-toe
```

## run-computer

> Run the C++ project against the computer

```bash
$MASK build
./build/tic-tac-toe -m computer
```
