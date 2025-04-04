# Memory Card Game

This is a simple memory card game built using the Raylib library. The game consists of a 4x4 grid of cards where the player needs to find matching pairs of cards. The goal is to match all pairs in the shortest time possible.


# Features

Simple and intuitive gameplay
4x4 grid of cards with different colors
Timer to track how fast you can match all pairs
High score saving and loading
Multiple game screens: Logo, Title, Tutorial, Gameplay, Ending


# Usage

Start the Game: Press 'ENTER' on the Title screen to start the game.
View Tutorial: Press 'T' on the Title screen to view the tutorial.
Restart the Game: Press 'R' during gameplay to restart the game.
Confirm Restart: Press 'Y' to confirm the restart or 'N' to cancel.
Play Again: Press 'ENTER' on the Ending screen to play again.


# High Scores

The game saves the fastest completion time in a file called "highscore.txt." The high score is loaded when the game starts and updated if the player completes the game in a shorter time.



# POP Raylib starter

Simple starter application for POP C assignment.

Please see materials on Blackboard for more details.

# Building

To build run the command:

```bash
/opt/pop/bin/build-wasm.sh src/main.c
```

This will generate a directory *out* with the WASM and index.html files for the 
Raylib program.

# Running

The very first time you run a POP WASM application you must run the command:

```bash
/opt/pop/bin/allocate_port.sh
```

You might need to start a new terminal instance for the update to take effect.
To check that everything is fine run the command:

```bash
echo $MY_PORT
```

This should output a 5 digit number.


To run the Raylib program in *out* simply run the command:

```bash
/opt/pop/bin/run-wasm.sh
```

This will run a web server that serves the *out* on the port you allocated above. This is forwarded from the 
remote server to your local machine, which means you can simply open the corresponding web page within a browser 
on your local machine using the address:

```bash
localhost:XXXXX
```

where *XXXXX* is the port number you allocated above.