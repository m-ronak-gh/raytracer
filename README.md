# Ray Tracer (C + SDL2)

A simple interactive **2D ray tracing visualizer** written in **C** using **SDL2**.
The project demonstrates the fundamentals of ray casting, light simulation, and geometric intersection detection.

## Demo
<img width="1195" height="727" alt="image" src="https://github.com/user-attachments/assets/d714dd19-8dcd-4c2f-a54c-eba558169b60" />

The program renders a scene where a light source emits hundreds of rays in all directions.
Rays stop when they collide with objects in the scene, creating a real-time visualization of light propagation.

## Features

* Real-time **ray casting** simulation
* **1000+ rays** emitted from a dynamic light source
* **Interactive light source** controlled by mouse movement
* **Circular obstacle collision detection**
* **SDL2-based rendering loop**
* Smooth real-time visualization of ray intersections

## Technologies Used

* **C**
* **SDL2**
* **Computational Geometry**
* **Basic Ray Tracing Algorithms**

## How It Works

1. A light source emits rays in all directions.
2. Each ray is stepped forward incrementally.
3. If a ray intersects an object (circle), it stops.
4. The ray is rendered from the source to the collision point.

This simulates basic light behavior and demonstrates the core idea behind ray tracing used in computer graphics.

## Project Structure

```
.
├── main.c        # Main program and rendering logic
├── Makefile      # Build configuration
└── README.md
```

## Requirements

You need **SDL2** installed.

### Ubuntu / Debian

```bash
sudo apt install libsdl2-dev
```

### Arch Linux

```bash
sudo pacman -S sdl2
```

### macOS (Homebrew)

```bash
brew install sdl2
```

## Build

Clone the repository and compile using `make`.

```bash
git clone https://github.com/m-ronak-gh/raytracer.git
cd raytracer
make
```

## Run

```
./raytracer
```

## Controls

| Action            | Control            |
| ----------------- | ------------------ |
| Move light source | Mouse              |
| Quit              | Close window / ESC |

## Learning Goals

This project was built to explore:

* Ray casting algorithms
* Geometric intersection testing
* Low-level graphics programming in C
* Real-time rendering using SDL2

## Future Improvements

* Support for **line segment walls**
* Multiple light sources
* Reflection / bouncing rays
* Spatial acceleration structures
* 3D ray tracing version
