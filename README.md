# Extrapoint 2 - Tetris for LandTiger Board (LPC1768)

A classic Tetris implementation developed for the **Computer Architectures** course at Politecnico di Torino. This project is designed to run on the LandTiger development board (LPC1768) using the Keil µVision environment.

## Key Features
- **Standard Gameplay**: A 20x10 grid with all 7 classic tetromino shapes (I, O, T, J, L, S, Z).
- **Advanced State Management**: Supports Start, Pause, and Game Over states.
- **Scoring Logic**: 
  - 10 points for every piece placed.
  - 100 points per line cleared.
  - 600 points for a "Tetris" (4 lines cleared simultaneously).
- **Persistent High Score**: Tracks and displays the TOP score across game sessions.
- **Hardware Optimization**: Uses the Repetitive Interrupt Timer (RIT) for efficient input polling and debouncing.

## Controls
| Peripheral | Action |
| :--- | :--- |
| **KEY1 (P2.11)** | Start / Pause / Restart |
| **KEY2 (P2.12)** | Hard Drop (Instant fall to the bottom) |
| **Joystick Up** | Rotate piece 90° clockwise |
| **Joystick Left/Right** | Move piece horizontally |
| **Joystick Down** | Soft Drop (Increases falling speed) |

## Technical Implementation
This project follows a "Flag-based" architecture to ensure system stability on the emulator:
1. **Interrupt Service (RIT)**: The RIT triggers every 50ms to check hardware inputs and handle timing for gravity. It raises flags to communicate with the main loop.
2. **Main Polling Loop**: All heavy graphical operations (GLCD rendering) and game logic updates are performed in the main loop to prevent CPU stalls and interrupt overlaps.
3. **Randomness**: Timer 0 runs as a free-running counter to provide a unique seed for the random piece generator whenever a new game starts.

## How to Run
1. Open the project in **Keil µVision**.
2. Select the **LANDTIGER** or **SW_Debug** target.
3. Ensure **"Scale RIT to emulator time"** is enabled in the LandTiger settings for correct gameplay speed.
4. Compile and Run.

## Project Disclaimer
This project was developed for academic purposes. It demonstrates low-level programming, interrupt management, and peripheral interfacing on ARM Cortex-M3 architecture.
