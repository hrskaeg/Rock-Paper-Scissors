# Rock Paper Scissors

## Description
Solution for the take-home assignment "Rock Paper Scissors".
Implemented rule engine for the game, with randomly generated computer moves. The game asks "best of how many games", and the user selects their move, and the computer makes its move.
Tests are included for testing the rule engine. The implementation uses only c++ standard libraries.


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
I wanted a clear separation between match state, rules and I/O. Everything that is part of match state or the rules lives in the rps namespace, to group the logic and avoid name collisions (e.g. another library that defines evaluate etc.) for extensibility.
Main is responsible only for I/O, with the exception of declaring a winner by comparing final scores.

Match state is held in the match object, which is responible for keeping count of rounds won by either contestant.

I implemented several functions as non-members, e.g the evaluate function and the random move generator, where i wanted the possibility for the tests to directly interface with these functions. This also seperates game rules from game state.
The non-member functions also includes toString functions for the enums.


### input parsing
I had several issues on the input parsing. My first approach was to read with std::cin, but during testing the trailing char's after a read was saved in the stream buffer, and was read by the next request from the program. I found some different implementations of ways to read only 1 integers from an input stream on stack overflow, and adjusted that implementation to become readInt().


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


#### Considerations on evaluation
This approach was chosen, as it made the code concise (1 line instead of 9 cases), and even with compiler optimization turning the switch case into jump tables, it would be a nested switch case statement (9 outcomes for 3 inputs), which would make it O(n^2) in memory space. The mod trick is just arithmetic instructions, and is thus O(1) in memory space, but the mod trick only works due to the cyclical properties of the game.
The runtime complexity is the same for both implementations (O(1)), as a jump table is single indexed now matter how large n is.
However, this is only relevant to Rock-Paper-Scissors variants extended to n options. 
It also saved time from writing the nested switch case out (even though i endedn up doing it for the testing anyways to confirm the logic was correct).


### Random move generation
The random move generator takes a seed as a parameter, so that testing is always deterministic. This way a certain move order from the computer can also be replayed, if certain move strategies were to be attempted.
Upon playing the game against the computer, the seed will be generated from the std::random_device(), which asks the OS for an unpredictable number, which becomes thes seed.This means that every time the program is run, a new seed will be generated. 
In testing however, for the testRandomMovesGenerateAllMoves(), we pass the same seed every time for deterministic testing.


### Testing
For testing we check the logic with asserts `assert(a == b)`. If the expression evaluates to 0(false), then the expression, sourcecode filename, and line number are sent to the standard error, and then abort() function is called, and the program terminates. 


### Tradeoffs
I explicitly mapped the enums of moves to integers, so that i could cast from int to a move (e.g. random move generator). This proposes a risk, that if the ordering of the moves in the enum is changed, then the game logic break. This also enables us to easily create variants of the games with >3 options.


## Assumptions
The exercise asks that it should be possible to play n times. I interpreted this as "best of n".
Draws dont count towards best of N. A best of 3 match can last more than 3 rounds, as i assumed that a winner of a match had to be found. No match can end in draws as is now.
Only odd numbers are accepted as inputs for game length on the I/O boundary, as matches are based on "best of x games". However, the constructor can be called directly with an even number, as the match object holds the member "roundsToWin".

The scope of the exercise was difficult for me to judge, so I refrained from implementing the features described in future work. I wanted my solution for the core game logic to be as concise and clear as possible.
Overall time spent: 10 hours, which includes time researching the game and its variants, and writing this README.


## Future work
Improving the input parsing on the I/O boundary, such as allowing input like "rock"/'r'. Also catching and handling exceptions, instead of unwinding to terminate the program.
The testing could also be improved, with more idiomatic printf debugging, to see what the tests are doing, when the test program is run.