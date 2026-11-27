This project will be a vehicle controlled using 2 separate Arduino UNO boards and several sensors for inputs.
It is a very simple non-practical project.

--- Control Board -> Arduino Uno

- Potentiometer for setting speed
- Joystick is used in order to choose direction
- UART message to the car board
- If it gets message, send to monitor wall detected and play a note


--- Car Board -> Arduino Uno

- Based on inputs, set the two motor speeds and directions
- This way, it moves in the given direction at the given speed
- If it finds an obstacle -> Play a different note & send message with UART


Notes act like a "handshake"
