# recurse-center-tic-tac-toe

This repository contains a simple implementation of Tic-Tac-Toe in C++ for the Recurse Center pair programming interview. It uses a Nix flake to provide a reproducible development shell with CMake for building the game.

## Getting Started

### Prerequisites

- [Nix](https://nixos.org/download.html) with flakes enabled
- (optional) [direnv](https://direnv.net/) for automatic environment loading

### Quick Start

1. Enter the development shell:

   ```bash
   nix develop
   ```

1. Or with direnv installed:

   ```bash
   direnv allow
   ```

### Running the Game

To build and run the game, there is a convenient command that uses the [Mask](https://github.com/jacobdeichert/mask) CLI task runner which is already included in the Nix shell to build and run the game.

```bash
mask run
```
