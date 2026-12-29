# Flipper Fox — Pocket Modular Handheld Arcade Console

**Solo Hardware, PCB, Mechanical CAD & Embedded Firmware Project (2024)**

A Flipper-Zero-sized handheld gaming console featuring an integrated Li-Ion battery, onboard charging circuit, 128×64 SSD1306 I2C OLED display, 5-way tactile button/joystick controls, custom KiCad PCB, SolidWorks enclosures, and built-in retro games.

---

## Highlights
- **Custom KiCad PCB (`hardware/kicad/`):** Complete schematic (`game fox.kicad_sch`), PCB layout (`game fox.kicad_pcb`), and custom symbol/footprint libraries.
- **Mechanical Enclosures (`mechanical/`):** SolidWorks assemblies (`regular/` and `with_rfid/` variants) modeling the compact pocket shell and PCB mounting geometry.
- **Multi-Game Embedded Firmware (`firmware/`):**
  - Unified menu & game engine (`firmware/main_console/flipper_fox_main.ino`, 729 lines) driving an SSD1306 128×64 OLED display with custom boot logo and tactile button navigation.
  - Built-in retro games & standalone modules (`firmware/standalone_games/`): **Flappy Bird**, **Snake**, **Tetris**, **Arkanoid**, and **Tic-Tac-Toe**.

---

## Repository Structure
```text
Flipper-Fox/
├── hardware/kicad/            # KiCad project, schematic, PCB layout & custom footprint library
├── mechanical/
│   ├── regular/               # Standard handheld SolidWorks enclosure assembly & parts
│   └── with_rfid/             # Enclosure variant with RFID module integration
├── firmware/
│   ├── main_console/          # Unified multi-game OLED menu & engine (flipper_fox_main.ino)
│   └── standalone_games/      # Standalone sketches (Flappy Bird, Snake, Tetris, Tic-Tac-Toe, boot logo)
└── docs/assets/               # Custom Flipper Fox graphics
```
