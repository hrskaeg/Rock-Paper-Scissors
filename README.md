# Rock Paper Scissors

## Description
Solution for the take-home assignment "Rock Paper Scissors".
Implemented rule engine for the game, with randomly generated computer moves. The game asks "best of how many games", and the user selects their move, and the computer makes its move.
Tests are included for testing the rule engine. The implementation uses only c++ standard libraries.

No AI was used during the entire time i was working on this task.


## Building
1. cmake -S . -B build
2. cmake --build build

## Usage
### Run the game
1. .\build\bin\rps.exe

### Run the tests
via ctest:
1. ctest --test-dir build --output-on-failure
via the test program:
1. .\build\bin\rps_tests.exe 

## Design and implementation

### Code overview
I wanted a clear logic separation between match state and rules, and i think this has been implemented satisfactory.
Main is responible for all I/O. The only game logic not in the match class, is when the winner is decided by comparing scores.

Match state is held in the match object, which is responible for keeping count of rounds won by either contestant.
I implemented several helper functions as non-members, e.g the evaluate function, where i wanted the possibility for the tests to interface with outside of the match class.
The non-member functions also includes toString functions for the enums, and the random move generator for the computers moves. 
Everything that is part of the rules or match state, is inside the RPS namespace.


### Round evaluation
Each move is mapped to an int between 0-2. I wanted to capture the cyclical relationship between each of the moves: "rock < paper < scissors < rock ...". Since we are representing each move as an int between 0-2, we can add 1 to the user move, and modulo with 3 to wrap around to find the option that beats the user's move:
`(user_move + 1) % 3 == pc_move`
When this is true, the user has lost, and the computer won.
For the implementation in game.cpp, we flip the terms, so we instead ask (does the user's move beat the computer's?) so we can evaluate with the ternary operator:
```cpp
Outcome evaluate(Move a, Move b) {
        if (a == b) return Outcome::Draw;

        //convert to int, and use mod trick described in README
        return (static_cast<int>(a) - static_cast<int>(b) + 3) % 3 == 1 ? Outcome::Win : Outcome::Lose;
    }
```
We add 3 to ensure resulting int is positive. If above is true the user wins.
However, this implementation requires a specific ordering of the move enum (0 must be beaten by 1, 1 by 2 etc.), but this is a fairly simple implementation detail, and int mapping is explicity made in the move enum.

### Random move generation
The random move generator takes a seed as a parameter, so that testing is always deterministic. This way a certain move order from the computer can also be replayed, if certain move strategies were to be attempted.

### Tradeoffs
I explicitly mapped the enums of moves to integers, so that i could cast from int to a move (e.g. random move generator). This proposes a risk, that if the ordering of the moves in the enum is changed, then the game logic break. Also the setup is not extensible to other variants of rock paper scissors (where > 3 moves are possible). However, support for a different variant of RPS, would require a revisit to the evaluate funtion aswell.


## Assumptions
The exercise asks that it should be possible to play n times. I interpreted this as "best of n".
Draws dont count towards best of N. A best of 3 match can last more than 3 rounds, as i assumed that a winner of a match had to be found. No games can end in draws as is now.
Only odd numbers are accepted as inputs for game length on the I/O boundary, as matches are based on "best of x games". However, the constructor can be called directly with an even number, as the match object holds the member "roundsToWin".



## Future work
Improving the input parsing on the I/O boundary, such as allowing input like "rock"/'r'. I wanted my solution to be as clear cut as possible, and refrained from implementing too much "noise" from the actual game logic