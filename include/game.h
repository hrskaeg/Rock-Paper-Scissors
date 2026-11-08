#ifndef GAME_H
#define GAME_H
#include <stdexcept>
#include <random>
#include <string>

//namespaced rock paper scissors.
namespace rps{

    //Move's player and computer can take
    enum class Move { Rock = 0, Paper = 1, Scissors = 2 };
    
    //Returns string given a move
    inline std::string ToString(Move m){
        switch (m)
        {
            case Move::Rock:        return "Rock";
            case Move::Paper:       return "Paper";
            case Move::Scissors:    return "Scissors";
        }
    }

    
    //outcome of a round
    enum class Outcome { Win, Lose, Draw };

    //Returns string given an outcome
    inline std::string ToString(Outcome o){
        switch (o)
        {
            case Outcome::Win:  return "Win";
            case Outcome::Lose: return "Lose";
            case Outcome::Draw: return "Draw";
        }
    }


     

    //Returns outcome for move a, given move b
    Outcome evaluate(Move a, Move b);


    class Match {
        public:
        Match(int roundsToWin) : roundsToWin_(roundsToWin) {}

        Outcome playRound(Move player, Move computer){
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
        
        //check if match is over by comparing wins with wins req
        bool isOver() const {
            return playerWins_ == roundsToWin_ || computerWins_ == roundsToWin_;
        }

        int playerWins(){return playerWins_;}
        int computerWins(){return computerWins_;}
        int roundsToWin(){return roundsToWin_;}
        int draws(){return draws_;}



        private:
        int roundsToWin_;
        int playerWins_ = 0, computerWins_ =  0, draws_ = 0; 
    };


    //random move generator for computer move
    Move randomMove(std::mt19937& rng);
}

#endif