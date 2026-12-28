# Electronic Foosball Table

An arcade-style foosball table that detects goals automatically, keeps score on an LCD, and plays music and sound effects. Built by a 5-person team in Fall 2026.

## Features
- Three game modes: first to 5, first to 10, and a 2-minute blitz
- Automatic goal detection with IR break-beam sensors
- Live score, game timer and match point alerts
- Background music, a goal jingle and a victory song
- Foul buttons that remove a point

## How to play
1. Press either player button to choose a game mode.
2. Press the start/reset button to begin the countdown.
3. Score goals. The table keeps count automatically.
4. If a player commits a foul or a goal is miscounted, press that player's button to remove a point.
5. Press start/reset to return to the menu.

## Parts
- Arduino Uno R3
- 4 IR break-beam sensor pairs (2 per goal)
- 16x2 character LCD (parallel, 4-bit mode)
- Passive piezo buzzer
- 3 push buttons

## Wiring
| Component | Arduino pins |
|---|---|
| LCD (RS, E, D4–D7) | 12, 11, 5, 4, 3, 2 |
| Player 1 sensors | 6, 7 |
| Player 2 sensors | A0, A1 |
| Player 1 / Player 2 buttons | 10, 13 |
| Start/reset button | 8 |
| Buzzer | 9 |

## How the code works
- The game moves between three states: menu, playing and game over.
- The timer uses `millis()`, so the game can keep checking the sensors while the clock runs.
- A 1-second cooldown keeps one goal from being counted twice.

## My role
I led the electronics design and was the primary programmer. I developed the three game modes and the LCD interface, and worked with teammates to integrate the IR sensors.
