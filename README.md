# LCD Adventure Game

An adventure RPG game built in C for the Basys MX3 microcontroller, displayed on a 16x2 character LCD. Built with MPLAB X.

## About

You control a hero navigating through a meadow, cave, and houses -- all rendered as custom pixel-art characters on the LCD. The goal is to rescue all 4 lost children, bring them to the old man, get the secret notes, and enter the castle to win.

## Gameplay

- **Move** with the directional buttons (up/down/left/right)
- **Interact** with nearby objects using the center button
- **View hero menu** (HP, inventory) by holding SW0

### World

The game has several areas:
- **Meadow** -- the main overworld with trees, water, enemies, houses, a cave entrance, and a castle
- **Cave** -- contains enemies, a shovel, and a lost child
- **Old Man's House** -- bring rescued children here; rescue all 4 to receive the castle notes
- **Child's House** -- locked, requires a key to enter

### Items

| Item | Use |
|------|-----|
| Shovel | Dig through water tiles |
| Key | Unlock the child's house |
| Children | Rescue and deliver to the old man |

### Combat

Encountering an enemy starts a fight. There are two fight types:
- **Switch fight** -- watch LED patterns and replicate them using the switches before time runs out
- **Analog fight** -- match a target number using the analog potentiometer before the timer expires

The 7-segment display shows a countdown timer during fights.

### Winning

1. Rescue all 4 children scattered across the meadow and cave
2. Bring them to the old man's house
3. Receive the musical notes (A B C D E F)
4. Go to the castle and play the notes on the keypad

## Hardware

- Basys MX3 microcontroller
    * 16x2 character LCD
    * 4x4 keypad
    * 8 switches (SW0-SW7)
    * 5 push buttons (up/down/left/right/center)
    * LEDs
    * 7-segment display
    * Analog potentiometer
    * RGB LED
    * Speaker

## Project Structure

| File | Purpose |
|------|---------|
| `main.c` | Game loop and mode switching |
| `def.h` | Hardware config, constants, tile types |
| `game_def.h` | Hero/enemy structs, game state |
| `screen.h` | LCD driver and custom character rendering |
| `maze.h` | Map layouts (meadow, cave, houses) and hero menu |
| `movement.h` | Movement, collision, and interaction logic |
| `fight.h` | Combat system (switch and analog fights) |
| `keypad.h` | 4x4 keypad input |
| `led.h` | LED control |
| `timer.h` | Timer configuration |
| `interrupts.h` | Interrupt handlers |
| `segment_display.h` | 7-segment display driver |
| `analog.h` | ADC / analog input |

## The Basys MX3
![Basys MX3](assets/basys_mx3.png)

## Some pics from the game
*Game start*
![Game Start](assets/game_img4.jpeg)
*The water pass*
![The water pass](assets/game_img1.jpeg)
*The first enemy*
![The first enemy](assets/game_img2.jpeg)
*The castle*
![The castle](assets/game_img3.jpeg)
