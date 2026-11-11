#include <iostream>
#include <cassert>
#include <random>
#include <set>

#include "game.h"

using namespace rps;


//calls evaluate with moves, and assert if evaluate correctly decides outcome
void testEvaluate(){
    assert(evaluate(Move::Rock, Move::Rock) == Outcome::Draw);
    assert(evaluate(Move::Rock, Move::Paper) == Outcome::Lose);
    assert(evaluate(Move::Rock, Move::Scissors) == Outcome::Win);
    assert(evaluate(Move::Paper, Move::Rock) == Outcome::Win);
    assert(evaluate(Move::Paper, Move::Paper) == Outcome::Draw);
    assert(evaluate(Move::Paper, Move::Scissors) == Outcome::Lose);
    assert(evaluate(Move::Scissors, Move::Rock) == Outcome::Lose);
    assert(evaluate(Move::Scissors, Move::Paper) == Outcome::Win);
    assert(evaluate(Move::Scissors, Move::Scissors) == Outcome::Draw);

}


void testMatchEndsWhenRoundsReachesTarget(){
    Match m(2);
    //check if match is over after 1 round has been won, in a game of first to 2
    m.playRound(Move::Rock, Move::Scissors);
    assert(!m.isOver());

    //check if match is over after 2 rounds have been won, in a game of first to 2
    m.playRound(Move::Paper, Move::Rock);
    assert(m.isOver());
}


void testDrawsDoNotEndMatch() {
    Match m(1);
    m.playRound(Move::Rock, Move::Rock);
    assert(!m.isOver());
}

void testRandomMoveProducesAllMoves(){
    //same seed efter time test runs
    std::mt19937 rng(67);
    
    //keep track of moves seen in a set (set ADT holds no duplicate values).
    std::set<Move> seen;
    for (int i = 0; i < 100; ++i) seen.insert(randomMove(rng));
    
    //size == 3 if all moves has been seen. Very unlikely that this test doesnt provide all moves P(fail) = 3 * (2/3)^100 -  3 * (1/3)^100 = very small number
    assert(seen.size() == 3);
}

int main(){
    testEvaluate();
    testMatchEndsWhenRoundsReachesTarget();
    testDrawsDoNotEndMatch();
    testRandomMoveProducesAllMoves();

    std::cout << "All tests passed\n";
    return 0;
}

