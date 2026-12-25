
# AIUB Campus — Interactive 2D Computer Graphics Project

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue)
![Graphics](https://img.shields.io/badge/Graphics-OpenGL-green)
![Library](https://img.shields.io/badge/Library-FreeGLUT-orange)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey)

An interactive 2D graphical recreation of the American International University-Bangladesh (AIUB) campus, developed using C++, OpenGL, and FreeGLUT.

Originally developed as a Computer Graphics course project. Following a minor plot twist in the project requirements, AIUB is no longer considered a suitable substitute for a village. Nevertheless, the campus lives on in this repository.

## Overview

The project recreates recognizable AIUB campus landmarks alongside animated objects, interactive vehicles, and four distinct time-of-day environments.

The scene demonstrates fundamental computer graphics concepts, including geometric transformations, primitive-based rendering, orthographic projection, animation, and event-driven programming.

## Features

- **Campus architecture:** Building D, NX-9, Annex 1, the spherical glass building, and the amphitheatre.
- **Four environmental presets:** Dawn, noon, evening, and night.
- **Animated Ferris wheel:** Adjustable rotational speed with 12 gondolas that remain upright during rotation.
- **Interactive car:** Controllable speed and direction along the campus road.
- **Animated aeroplane:** Adjustable speed, contrails, navigation lights, and sound effects.
- **Dynamic clouds:** Continuous movement with seamless wraparound.
- **Environmental lighting:** Time-dependent sky gradients, illuminated windows, pathway lamps, and vehicle lights.
- **Campus surroundings:** Sports courts, parking areas, trees, gardens, and walkways.

## Screenshots

| Dawn | Noon |
| :---: | :---: |
| ![Dawn](screenshots/dawn.png) | ![Noon](screenshots/noon.png) |

| Evening | Night |
| :---: | :---: |
| ![Evening](screenshots/evening.png) | ![Night](screenshots/night.png) |

## Interactive Controls

| Input | Action |
|---|---|
| `1` | Dawn mode |
| `2` | Noon mode |
| `3` | Evening mode |
| `4` | Night mode |
| `N` | Toggle between night and noon |
| `↑` | Increase aeroplane speed |
| `↓` | Decrease aeroplane speed |
| `W` | Increase car speed |
| `S` | Decrease car speed |
| `A` | Drive left |
| `D` | Drive right |
| Left Mouse Button | Increase Ferris wheel speed |
| Right Mouse Button | Decrease Ferris wheel speed |
| `Esc` | Exit application |

## Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Application logic, geometry, and animation |
| OpenGL | Rendering graphical primitives |
| GLU | Orthographic coordinate projection |
| FreeGLUT | Window management, input handling, and timers |
| WinMM | Asynchronous audio playback |
| MinGW | Compilation and linking |

## Getting Started

### Prerequisites

- Windows operating system
- MinGW C++ compiler
- OpenGL and GLU libraries
- FreeGLUT
- Windows Multimedia Library (WinMM)

Ensure that the compiler and required libraries are correctly configured before building the project.

### Compilation

Open a terminal in the project directory and execute:

```bash
g++ aiub_campus.cpp -o aiub_campus.exe -lfreeglut -lopengl32 -lglu32 -lwinmm
```

### Running the Application

```powershell
.\aiub_campus.exe
```

Ensure that `plane.wav` is present in the working directory for aeroplane sound playback.

## Suggested Repository Structure

```text
AIUB-Campus/
├── aiub_campus.cpp
├── plane.wav
├── screenshots/
│   ├── dawn.png
│   ├── noon.png
│   ├── evening.png
│   └── night.png
├── README.md
└── AIUB Campus - Computer Graphics Project Report.pdf
```

## Technical Implementation

The application renders an 800 × 800 window using a two-dimensional orthographic coordinate system ranging from -10 to +10 along both axes.

### Rendering Pipeline

```mermaid
flowchart TD
    A[Initialize Application] --> B[Register Callbacks]
    B --> C[FreeGLUT Event Loop]
    C --> D[Process Input and Timers]
    D --> E[Update Scene State]
    E --> F[Render Scene]
    F --> C
```

### Animation System

- A 25 ms timer updates the Ferris wheel, aeroplane, and car.
- A 100 ms timer handles cloud movement.
- Translation and rotation transformations control animated objects.
- Counter-rotation keeps the Ferris wheel gondolas upright.
- Callback functions process keyboard and mouse interactions.
- Aircraft audio is triggered when the aeroplane enters the visible scene.

### Computer Graphics Concepts Demonstrated

- Geometric primitives
- Translation and rotation
- Hierarchical transformations
- Matrix stack operations
- Orthographic projection
- Color interpolation
- Layer-based rendering
- Timer-driven animation
- Event-driven programming

## Known Limitations

- Fixed-coordinate, two-dimensional scene.
- Window resizing may distort the original aspect ratio.
- Animation speed depends on timer callback execution.
- Audio playback is Windows-dependent.
- Double buffering is not explicitly requested during initialization.
- The Ferris wheel cannot be stopped completely.

## Future Improvements

- Resolution-independent rendering.
- Explicit double buffering.
- Delta-time-based animation.
- Modularization of object-rendering functions.
- Cross-platform audio support.
- Additional campus landmarks and interactive elements.

## Academic Context

- **Institution:** American International University-Bangladesh (AIUB)
- **Department:** Computer Science
- **Faculty:** Faculty of Science and Technology
- **Course:** Computer Graphics
- **Semester:** Fall 2026–27

## Contributors

-  Md. Zahidul Islam Navil
- MD Arafat Hossain
- Zabir Taki Saheel
- Md. Hafiz Sarker

## Disclaimer

This is an unofficial, educational recreation of the AIUB campus and is not intended to be an architecturally accurate representation.

---

*Built with C++, OpenGL, and a slightly unconventional interpretation of the word "village." LOL*
