# Breakout — SFML 3.1.0

A classic Breakout-style arcade game built with **C++17** and **SFML 3.1.0**.  
Bounce the ball off the paddle, destroy all bricks, and survive as long as you can.

---

## Gameplay

- Control the paddle with **A / D** keys
- Destroy all bricks to advance to the next round
- Lose a life when the ball falls below the paddle
- Game over when all **3 lives** are spent — press **R** to restart

---

## Screenshots

> *Add screenshots here after first build*

---

## Project Structure

```
project/
├── main.cpp        # Entry point — creates and runs Game
├── game.h/.cpp     # Game loop, state machine, collision orchestration
├── board.h/.cpp    # Paddle — movement, boundary clamping
├── ball.h/.cpp     # Ball — physics, reflection, deflection
├── brick.h/.cpp    # Single brick — state (active/destroyed)
├── level.h/.cpp    # Brick grid — construction, draw, completion check
├── assets/
│   └── img/
│       └── icon.png
└── README.md
```

---



## Architecture

The project follows a simple **object-oriented decomposition** — each class owns exactly one concern (Single Responsibility Principle).

```
main()
  └── Game                  owns the game loop and all state
        ├── Board           paddle physics and input
        ├── Ball            ball physics and velocity vector
        └── Level
              └── Brick[]   individual brick lifetime
```



### Game Loop

```
while (window.isOpen())
{
    processEvents()   ← OS events, keyboard input
    update(dt)        ← physics, collisions, state transitions
    render()          ← draw everything to screen
}
```



### State Machine


| State      | Description                               |
| ---------- | ----------------------------------------- |
| `Playing`  | Normal gameplay                           |
| `GameOver` | All lives lost — shows score, waits for R |




### Collision Detection

All collisions use **AABB** (Axis-Aligned Bounding Box) via `sf::FloatRect::findIntersection()`.

**Ball vs Paddle** — deflection angle depends on hit position:

- Center hit → ball goes straight up
- Edge hit → ball deflects sharply sideways
- Speed magnitude is always preserved (Pythagorean decomposition)

**Ball vs Brick** — hit side determined by minimum overlap:

- Smaller horizontal overlap → side hit → `reflectX()`
- Smaller vertical overlap → top/bottom hit → `reflectY()`

**Depenetration** is applied after every paddle collision to prevent the ball from getting stuck inside the shape.

---



## Building



### Requirements


| Dependency    | Version             |
| ------------- | ------------------- |
| Visual Studio | 2022 (v145 toolset) |
| SFML          | 3.1.0               |
| C++ Standard  | C++17               |
| Platform      | Windows x64         |




### SFML Setup

1. Download [SFML 3.1.0](https://www.sfml-dev.org/download/) for Windows (Visual C++ 17 64-bit)
2. Extract to a path without spaces, e.g. `C:\SFML\SFML-3.1.0\`
3. In `test.vcxproj`, update the include and library paths to match your SFML location:

```xml
<AdditionalIncludeDirectories>C:\SFML\SFML-3.1.0\include</AdditionalIncludeDirectories>
<AdditionalLibraryDirectories>C:\SFML\SFML-3.1.0\lib</AdditionalLibraryDirectories>
```



### Build Steps

1. Open `test.slnx` in Visual Studio 2022
2. Select **Debug | x64** configuration
3. Press **Ctrl+Shift+B** to build
4. Run with **F5**

> On first run, SFML `.dll` files must be present next to the executable.  
> The Release build post-step copies them automatically via `xcopy`.  
> For Debug builds, copy the `*-d.dll` files from `SFML-3.1.0\bin\` manually.

---



## Controls


| Key | Action                          |
| --- | ------------------------------- |
| `A` | Move paddle left                |
| `D` | Move paddle right               |
| `R` | Restart (Game Over screen only) |


---



## Key C++ & SFML Concepts Used



### Delta Time

All movement is frame-rate independent:

```cpp
float dt = m_clock.restart().asSeconds();
position += velocity * dt;
```



### SFML 3 Event System

Uses the new type-safe variant-based event API:

```cpp
if (const auto* key = event->getIf<sf::Event::KeyPressed>())
    if (key->code == sf::Keyboard::Key::R) { ... }
```



### `std::optional<sf::Text>`

`sf::Text` requires a loaded `sf::Font` at construction time.  
`std::optional` defers construction until the font is ready, avoiding dangling references.

### Velocity Vector Reflection

```
reflectX()  →  velocity.x *= -1   (side walls, side brick hit)
reflectY()  →  velocity.y *= -1   (top wall, top/bottom brick hit)
deflect()   →  angle based on paddle hit position (preserves speed magnitude)
```



### Anonymous Namespace

Internal level constants are scoped to `level.cpp` only:

```cpp
namespace
{
    constexpr int COLS = 8;
    constexpr int ROWS = 5;
    ...
}
```

---



## Scoring


| Event           | Points |
| --------------- | ------ |
| Brick destroyed | +10    |


Score is displayed in the top-right corner and persists across level resets within the same game session.

---



## Potential Extensions

- **Multiple levels** — load brick layouts from text files
- **Power-ups** — falling items on brick destruction (wide paddle, multi-ball)
- **Brick health** — add `m_health` to `Brick`; bricks change color before breaking
- **Main menu** — add `Menu` state to `GameState`, render with `sf::Text`
- **Sound effects** — `sf::Sound` + `sf::SoundBuffer` on ball hits
- **High score** — persist best score to file with `std::ofstream`
- **Framerate cap** — `m_window.setFramerateLimit(60)` to reduce CPU usage

---



## License

This project is for educational purposes.  
SFML is licensed under the [zlib/png license](https://www.sfml-dev.org/license.php).