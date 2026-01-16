# London-Bridge-Graphics-

# London Bridge Graphics

A 2D OpenGL/GLUT graphics project that renders an animated scenic view around a bridge (London Bridge themed). The scene includes animated elements such as clouds, airplane, sun, rotating bridge/bridge halves, ships, windmill blades, cars/traffic, raining effects, and day/night mode. This project is implemented in C++ using the legacy OpenGL immediate mode and GLUT.

---

## Table of Contents

- [Preview](#preview)
- [Features](#features)
- [Dependencies](#dependencies)
- [Build and Run](#build-and-run)
- [Controls & Shortcuts](#controls--shortcuts)
- [Project Structure](#project-structure)
- [Customization & Extending](#customization--extending)
- [Troubleshooting](#troubleshooting)
- [License & Contact](#license--contact)

---

## Features

- Day / night scene variations
- Moving clouds and airplane
- Sun movement
- Rotating windmill blades
- Rotating bridge sections (opening/closing)
- Moving ships on the river
- Rain effect (large configurable number of raindrops)
- Basic traffic/car movement and traffic light interactions
- Layered scenery (mountains, trees, grass, river)

---

## Dependencies

You need a C++ compiler and OpenGL development libraries.

- C++ compiler (g++, clang++)
- OpenGL (GL)
- GLU (optional)
- GLUT or FreeGLUT
- math.h (standard C/C++ math)

Recommended packages (Linux apt / Fedora names may vary):
- Ubuntu/Debian: `sudo apt install build-essential freeglut3-dev libglu1-mesa-dev libgl1-mesa-dev`
- Fedora: `sudo dnf install freeglut-devel mesa-libGL-devel mesa-libGLU-devel`
- macOS: Xcode command line tools and use frameworks (see macOS notes below)
- Windows: Install MinGW or MSYS2 and FreeGLUT/GLUT libraries; link with `-lopengl32 -lglu32 -lfreeglut` or configure via Visual Studio

---

## Build and Run

Open a terminal in the repository directory, then:

Linux (g++ / FreeGLUT):
- Compile:
  g++ 22-49029-3_Sec_C_Graphics.cpp -o LondonBridge -lGL -lGLU -lglut -lm
- Run:
  ./LondonBridge

macOS (using system frameworks):
- Compile:
  clang++ 22-49029-3_Sec_C_Graphics.cpp -o LondonBridge -framework OpenGL -framework GLUT -lm
- Run:
  ./LondonBridge

Windows (MinGW / MSYS2 example):
- Compile (adjust include/link paths according to your FreeGLUT installation):
  g++ 22-49029-3_Sec_C_Graphics.cpp -o LondonBridge.exe -lopengl32 -lglu32 -lfreeglut -lm
- Run:
  LondonBridge.exe

Notes:
- If your system uses `freeglut` with a different library name (e.g., `-lfreeglut`), adjust accordingly.
- If compilation fails due to missing headers / libs, install the development packages for your OS (see Dependencies).

---

## Controls & Shortcuts

This project includes animation toggles and interactive behaviors. The exact key bindings are defined in the source file(s). Based on the code variables and common conventions, likely controls include (verify in the source for exact keys — see the `main` / keyboard callback to confirm):

- `c` — toggle moving clouds
- `a` — start/stop airplane movement
- `s` — move or toggle the sun (day <-> sunset animation)
- `r` — toggle rain
- `n` — toggle night mode (switches colors to darker palette)
- `w` — start/stop windmill blade rotation
- `b` — toggle bridge rotation (open/close)
- `t` — toggle traffic / cars
- `Space` — pause / resume animations (if implemented)
- `Esc` or `q` — quit the application

If you want, I can scan the repository to extract the exact keyboard and mouse callbacks and update this section precisely.

---

## Project Structure

- 22-49029-3_Sec_C_Graphics.cpp — Main source implementing rendering, animation state, and scene objects (bridge, river, trees, windmill, clouds, rain, ships, etc.)
- (No external assets required — shapes are drawn procedurally)

If the repo contains additional source files or helper modules, list them here to help contributors navigate.

---

## Customization & Extending

Ideas to extend or modernize the project:

- Replace legacy immediate-mode OpenGL calls with modern OpenGL (VBO/VAO + GLSL shaders)
- Add textured assets (PNG/JPEG) for more realistic visuals (use SOIL/stb_image or similar)
- Add sound effects (bridge creak, rain, ship horn) via an audio library (OpenAL, SDL2_mixer)
- Add GUI controls (ImGui or simple keyboard menu) to toggle features at runtime
- Add a configuration file for animation speeds, colors, and toggles
- Export frames / record a short video of the animation

---

## Troubleshooting

- Compilation errors referencing `GL/glut.h`:
  - Ensure FreeGLUT or GLUT development headers are installed.
  - On Debian/Ubuntu: `sudo apt install freeglut3-dev`
- Linker errors about `-lGL`, `-lGLU`, or `-lglut`:
  - Ensure the corresponding libraries are installed and your compiler linker can find them.
- Black/blank window:
  - Confirm the render function (main loop) is being invoked and that the viewport/projection is set up correctly.
- Missing features or incorrect controls:
  - Check the keyboard/mouse callback implementations in the source (`main`, `glutKeyboardFunc`, `glutSpecialFunc`, `glutMouseFunc`).

---

## Contributing

Contributions are welcome. Suggestions:
1. Fork the repository.
2. Create a feature branch (e.g., `feature/modernize-shaders`).
3. Make changes and test on your platform.
4. Open a pull request describing your changes.

Please include platform and build instructions for any new deps you introduce.

---

## License

Add an appropriate license file like MIT, Apache-2.0 to the repository if you want to allow others to reuse and contribute. If you want, I can add a recommended LICENSE file.

---

## Contact

Repository owner / primary author: rakib75464

---
