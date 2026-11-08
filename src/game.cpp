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

    Outcome Match::playRound(Move player, Move computer){
            if (isOver()) throw std::logic_error("Match is over");
            //evaluate move
            Outcome o = evaluate(player, computer);
            
            //update match state
            switch (o)
            {
            case Outcome::Win:
                playerWins_++;
                break;
            case Outcome::Lose:
                computerWins_++;
                break;
            case Outcome::Draw:
                draws_++;
                break; 
            }
            return o;
        }
    }