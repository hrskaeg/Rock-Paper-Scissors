#include "game.h"

namespace rps{
    Outcome evaluate(Move a, Move b) {
        if (a == b) return Outcome::Draw;

        //convert to int, and use mod trick described in README
        return (static_cast<int>(a) - static_cast<int>(b) + 3) % 3 == 1 ? Outcome::Win : Outcome::Lose;
    }


    // seed is passed
    Move randomMove(std::mt19937& rng){
        //provide range for number
        std::uniform_int_distribution<int> dist(0,2);
        
        //cast int into move (enum explicitly numbered)
        return static_cast<rps::Move>(dist(rng)); 
    }
}