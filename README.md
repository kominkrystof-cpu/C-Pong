# Pong Game in C++

A classic Pong game implemented in C++ using the SFML library.

## Prerequisites

You need to install SFML (Simple and Fast Multimedia Library) on your Linux system.

### Installing SFML on Ubuntu/Debian

```bash
sudo apt-get update
sudo apt-get install libsfml-dev
```

### Installing SFML on Fedora

```bash
sudo dnf install SFML-devel
```

### Installing SFML on Arch Linux

```bash
sudo pacman -S sfml
```

## Building the Game

1. Make sure you have CMake installed:
```bash
sudo apt-get install cmake  # Ubuntu/Debian
sudo dnf install cmake      # Fedora
sudo pacman -S cmake        # Arch Linux
```

2. Create a build directory and compile:
```bash
mkdir build
cd build
cmake ..
make
```

3. Run the game:
```bash
./pong
```

## Controls

- **Left Paddle**: W (up) / S (down)
- **Right Paddle**: Arrow Up / Arrow Down
- **Close Window**: Click the X button or press Alt+F4

## Game Features

- Two-player local multiplayer
- Score tracking
- Ball physics with wall bouncing
- Paddle collision detection
- 60 FPS gameplay

## Technical Details

- Window size: 800x600
- Built with SFML 2.5+
- C++17 standard
- Uses CMake for build management
