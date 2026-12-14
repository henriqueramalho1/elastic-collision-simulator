# Elastic Collision Simulator

A two-dimensional graphical simulator of elastic collisions between balls. Each ball is a circle that moves in a straight line. When two circles touch, the program exchanges the velocity components along the line joining their centers and leaves the tangential component unchanged. With equal masses, that conserves the pair's momentum and kinetic energy.

Drawing uses [SFML](https://www.sfml-dev.org/) 2.5 or newer, including SFML 3. The repository is [github.com/henriqueramalho1/elastic-collision-simulator](https://github.com/henriqueramalho1/elastic-collision-simulator).

There is no gravity and no friction. Time advances by the duration of each frame, in seconds. Velocity is in pixels per second.

## Controls

The window opens at 800×600 pixels with the title `Collider`.

| Action | Effect |
| --- | --- |
| Left click | Creates a blue ball of radius 50 px at the cursor, with initial velocity (200, 100) px/s and mass 1. Actions are at least 0.5 s apart. |
| Right click | Removes the most recently created ball, with the same delay. |
| Close the window | Quits the program. |

On every contact, the terminal prints the velocities and the kinetic energy of the pair before and after the response. Every ball has mass 1, so the printed value is

```math
\tfrac{1}{2}\lvert\vec{v}_1\rvert^2 + \tfrac{1}{2}\lvert\vec{v}_2\rvert^2
```

## Physics of elastic collisions

An elastic collision is a collision in which no mechanical energy is lost to heat, sound, or permanent deformation. Two quantities of the pair are conserved: momentum (linear momentum) and kinetic energy.

The momentum of a body is

```math
\vec{p} = m\vec{v}
```

For two balls, before and after the collision:

```math
m_1\vec{v}_1 + m_2\vec{v}_2 = m_1\vec{v}_1' + m_2\vec{v}_2'
```

The kinetic energy is

```math
K = \frac{1}{2} m_1 \lvert\vec{v}_1\rvert^2 + \frac{1}{2} m_2 \lvert\vec{v}_2\rvert^2
```

and, in an elastic collision,

```math
\frac{1}{2} m_1 \lvert\vec{v}_1\rvert^2 + \frac{1}{2} m_2 \lvert\vec{v}_2\rvert^2 = \frac{1}{2} m_1 \lvert\vec{v}_1'\rvert^2 + \frac{1}{2} m_2 \lvert\vec{v}_2'\rvert^2
```

The prime marks the quantity after the collision. These two laws alone are not enough to find $`\vec{v}_1'`$ and $`\vec{v}_2'`$ in two dimensions: they give three scalar equations and four unknowns. For smooth spheres, the contact force points along the line joining the centers, and that closes the problem. Only the velocity component along that direction changes. The component perpendicular to it, the tangential component, stays as it was.

### One-dimensional collision

If the motion is only along a line, the solution that conserves both quantities is

```math
v_1' = \frac{m_1 - m_2}{m_1 + m_2}\, v_1 + \frac{2 m_2}{m_1 + m_2}\, v_2
```

```math
v_2' = \frac{2 m_1}{m_1 + m_2}\, v_1 + \frac{m_2 - m_1}{m_1 + m_2}\, v_2
```

Two cases used by this simulator:

- **Equal masses** ($`m_1 = m_2`$): the velocities are exchanged, $`v_1' = v_2`$ and $`v_2' = v_1`$.
- **A fixed wall**, which corresponds to $`m_2 \to \infty`$ and $`v_2 = 0`$: the ball rebounds with its velocity reversed, $`v_1' = -v_1`$, and the wall does not move. The ball's kinetic energy is conserved. Its momentum is not, because the wall absorbs the impulse.

### Two-dimensional collision

The simulator is two-dimensional. Let $`\vec{p}_1`$ and $`\vec{p}_2`$ be the positions of the centers. The normal direction, from the center of ball 2 toward the center of ball 1, is the unit vector

```math
\hat{n} = \frac{\vec{p}_1 - \vec{p}_2}{\lvert\vec{p}_1 - \vec{p}_2\rvert}
```

A tangential unit vector, perpendicular to $`\hat{n}`$, is

```math
\hat{t} = (n_y, -n_x)
```

The normal and tangential parts of ball 1's velocity are

```math
u_1 = \vec{v}_1 \cdot \hat{n}, \qquad \vec{v}_{1t} = (\vec{v}_1 \cdot \hat{t})\,\hat{t}
```

and the same for ball 2, with index 2. The one-dimensional collision above applies to the scalars $`u_1`$ and $`u_2`$:

```math
u_1' = \frac{m_1 - m_2}{m_1 + m_2}\, u_1 + \frac{2 m_2}{m_1 + m_2}\, u_2
```

```math
u_2' = \frac{2 m_1}{m_1 + m_2}\, u_1 + \frac{m_2 - m_1}{m_1 + m_2}\, u_2
```

The velocity after the collision is the new normal component plus the old tangential component:

```math
\vec{v}_1' = u_1'\,\hat{n} + \vec{v}_{1t}, \qquad \vec{v}_2' = u_2'\,\hat{n} + \vec{v}_{2t}
```

When $`m_1 = m_2`$, this reduces to exchanging the normal components and keeping the tangential ones:

```math
\vec{v}_1' = u_2\,\hat{n} + \vec{v}_{1t}, \qquad \vec{v}_2' = u_1\,\hat{n} + \vec{v}_{2t}
```

The sum $`m(u_1 + u_2)`$ does not change, so momentum along $`\hat{n}`$ is conserved. The sum of squares $`u_1^2 + u_2^2`$ does not change either, so kinetic energy is conserved. The tangential part does not take part in the collision.

### Collision detection in this code

`GerenciadorColisoes::checkCollisions` walks every pair of balls once (`i` with every `j > i`). `testCollisions` computes the distance between the centers and treats the circles as touching when they overlap or meet:

```math
\lvert\vec{p}_1 - \vec{p}_2\rvert \le r_1 + r_2
```

The radii come from `Bola::getRadius`. The position used is the logical position of the center, not a continuous test along the path. If two balls pass through each other during a frame (a displacement larger than the sum of the radii), the contact can be missed. With this program's initial velocities and a frame of about 16 ms, the displacement is a few pixels, much smaller than the 100 px diameters, so that only shows up when a frame takes a long time.

The test does not look at whether the balls are approaching or separating. Any overlapping pair receives the response below, in list order, in the same frame. Three balls in contact at once are not solved as a single system: the second collision already uses the velocity that came out of the first.

### Collision response in this code

`resolveCollision` does two things.

First it pushes the centers apart along $`\hat{n}`$, to undo the penetration. With

```math
\delta = r_1 + r_2 - \lvert\vec{p}_1 - \vec{p}_2\rvert
```

each ball moves by half of the overlap:

```math
\vec{p}_1 \leftarrow \vec{p}_1 + \frac{\delta}{2}\hat{n}, \qquad \vec{p}_2 \leftarrow \vec{p}_2 - \frac{\delta}{2}\hat{n}
```

This is a geometric correction, not an impulse: it keeps the circles from staying inside each other on the next frame. The unit vector is computed before that displacement.

It then applies the equal-mass case. `Bola` stores `mass`, but the value is always `1` and the response does not read `getMass()`. There is no way to create balls of different masses. The code projects the velocities onto $`\hat{n}`$ and $`\hat{t}`$ and builds

```cpp
newVel1 = projVel2 + perpendicularVel1;
newVel2 = projVel1 + perpendicularVel2;
```

which is exactly

```math
\vec{v}_1' = u_2\hat{n} + \vec{v}_{1t}, \qquad \vec{v}_2' = u_1\hat{n} + \vec{v}_{2t}
```

If the two centers coincide,

```math
\lvert\vec{p}_1 - \vec{p}_2\rvert = 0
```

and the normalization divides by zero. With the separation above, that only happens if the balls are created at the same point.

Motion from one frame to the next is in `Bola::update`:

```math
\vec{p} \leftarrow \vec{p} + \vec{v}\,\Delta t
```

`GerenciadorGrafico` measures $`\Delta t`$ with `sf::Clock`, in seconds, at the start of the frame. The order in `Simulador::executar` is: update $`\Delta t`$, read events, integrate positions (and the walls), resolve collisions between balls, draw.

### Window borders

The walls are the fixed 800×600 px rectangle, the same size as the window when it opens. `Bola::update` keeps the center at least one radius away from the border. If the ball crosses the left or right edge, `x` is clamped to the limit and $`v_x`$ changes sign. If it crosses the top or bottom edge, the same happens to `y` and $`v_y`$.

That is the one-dimensional collision against a fixed wall: the component perpendicular to the wall reverses and the other stays the same. The ball's kinetic energy is conserved. Resizing the window does not move these walls; they stay at $`x = 0`$, $`x = 800`$, $`y = 0`$, and $`y = 600`$.

## How to build and run

You need a C++17 compiler (GCC 9 or newer, Clang 9 or newer, or Apple Clang 12 or newer), CMake 3.16 or newer, and SFML 2.5, 2.6, or 3.x, with the graphics, window, and system modules. CMake looks for SFML 3 first and, if it is not there, for SFML 2.5 or 2.6.

The commands below assume the terminal is at the repository root, the directory that contains `CMakeLists.txt`.

### Linux: Debian, Ubuntu, and derivatives

On Debian and Ubuntu, `libsfml-dev` is SFML 2.5 or 2.6, depending on the distribution release. Ubuntu 22.04 ships 2.5.1 and Ubuntu 24.04 ships 2.6.1. Both work.

```bash
sudo apt update
sudo apt install build-essential cmake libsfml-dev
cmake -S . -B build
cmake --build build
./build/elastic-collision-simulator
```

`libsfml-dev` pulls in the shared libraries (`libsfml-graphics`, `libsfml-window`, `libsfml-system`) and the headers. A graphical session is required: the program opens a window. In a terminal-only session, with no display, SFML does not create the window.

### Linux: Fedora

Fedora 43 through 45 ship SFML 2.6 in the `SFML-devel` package.

```bash
sudo dnf install gcc-c++ cmake SFML-devel
cmake -S . -B build
cmake --build build
./build/elastic-collision-simulator
```

### Linux: Arch Linux

Arch's `sfml` package is SFML 3.

```bash
sudo pacman -S --needed base-devel cmake sfml
cmake -S . -B build
cmake --build build
./build/elastic-collision-simulator
```

### macOS

On macOS the compiler comes from the Xcode Command Line Tools. If `clang++` is not installed yet:

```bash
xcode-select --install
```

Homebrew installs SFML 3 with `brew install sfml`. On Apple Silicon, CMake does not search `/opt/homebrew` by itself, so the Homebrew prefix is passed at configure time:

```bash
brew install cmake sfml
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix)"
cmake --build build
./build/elastic-collision-simulator
```

`brew --prefix` is `/opt/homebrew` on Apple Silicon and `/usr/local` on Intel.

The `sfml@2` formula (SFML 2.6.2) also works. It is not linked into Homebrew's default prefix, so point CMake at its own prefix:

```bash
brew install cmake sfml@2
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix sfml@2)"
cmake --build build
./build/elastic-collision-simulator
```

If CMake was already generated against a different SFML, delete the `build` directory before configuring again.

### What CMake produces

The executable is named `elastic-collision-simulator` and is written to `build/`. After a source change, `cmake --build build` is enough to rebuild. To compile on several cores: `cmake --build build -j`.

If SFML lives in some other prefix, pass `-DCMAKE_PREFIX_PATH` with the directory that contains `lib/cmake/SFML`.

## Code

| File | Role |
| --- | --- |
| `Colisoes/Colisoes.cpp` | `main`: creates the simulator and calls `executar` |
| `Colisoes/Simulador.cpp` | Frame loop: time, events, motion, collisions, drawing |
| `Colisoes/GerenciadorGrafico.cpp` | Window, clock, and drawing |
| `Colisoes/GerenciadorEventos.cpp` | Close the window, create and remove balls |
| `Colisoes/GerenciadorColisoes.cpp` | Collision detection and response |
| `Colisoes/Bola.cpp` | Circle, integration, and walls |
| `Colisoes/ListaBolas.cpp` | The list of balls |
| `Colisoes/ControladorVetorial.cpp` | Length, normalization, dot product, and a rotation the collision does not use |

`DiagramaColisoes.pdf`, at the repository root, is the project's original diagram.

`stdafx.h` only gathers the shared includes (`SFML/Graphics.hpp`, `<cmath>`, the standard vector, and string). It is not a required precompiled-header step: CMake compiles the sources like any other C++ program.
