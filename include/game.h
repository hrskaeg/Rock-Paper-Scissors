#ifndef GAME_H
#define GAME_H
#include <stdexcept>
#include <random>
#include <string>

//namespaced rock paper scissors.
namespace rps{

    //Move's player and computer can take
    enum class Move { Rock = 0, Paper = 1, Scissors = 2 };
    
    //Returns string given a move. Throws if value is out of range (invalid cast etc.)
    inline std::string ToString(Move m){
        switch (m)
        {
            case Move::Rock:        return "Rock";
            case Move::Paper:       return "Paper";
            case Move::Scissors:    return "Scissors";
        }
        //throw if none of the above cases
        throw std::invalid_argument("invalid move");
    }

    
    //outcome of a round
    enum class Outcome { Win, Lose, Draw };

    //Returns string given an outcome. Throws if value is out of range (invalid cast etc.)
    inline std::string ToString(Outcome o){
        switch (o)
        {
            case Outcome::Win:  return "Win";
            case Outcome::Lose: return "Lose";
            case Outcome::Draw: return "Draw";
        }
        //throw if none of the above cases
        throw std::invalid_argument("invalid outcome");
    }
    

    //Match class. Holds and updates game state.
    class Match {
        public:
        //constructor: throws on non-positive integers
        Match(int roundsToWin) : roundsToWin_(roundsToWin) {
            if (roundsToWin <= 0){
                throw std::invalid_argument("roundsToWin must be > 0");
            }
        }

        //plays a round given player move and computer moves. Updates match state internally. Throws if called when match isOver.
        Outcome playRound(Move player, Move computer);
        
        //check if match is over by comparing wins with wins req
        bool isOver() const {
            return playerWins_ == roundsToWin_ || computerWins_ == roundsToWin_;
        }
        

        //getters

        int getPlayerWins() const{return playerWins_;}
        int getComputerWins() const{return computerWins_;}
        int getRoundsToWin() const{return roundsToWin_;}
        int getDraws() const{return draws_;}



        private:
        const int roundsToWin_; // const: once initialized not changed.
        int playerWins_ = 0, computerWins_ =  0, draws_ = 0; 
    };


    //Returns outcome for move a, given move b
    Outcome evaluate(Move a, Move b);

    //random move generator for computer move. Random-Number-Generator is passed.
    Move randomMove(std::mt19937& rng);
}

#endif