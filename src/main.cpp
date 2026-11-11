#include "game.h"
#include <iostream>
#include <random>
#include <sstream>


//new seed every time program runs
std::mt19937 rng(std::random_device{}()); 

//Reads one int. Returns true only if userinput contains exactly one integer. Throws if input has ended.
bool readInt(int& out) {
    std::string line;
    if (!std::getline(std::cin, line)) throw std::runtime_error("input closed");

    //converting string to stream for >> operator
    std::istringstream iss(line);
    char extra;
    return (iss >> out) && !(iss >> extra);  // number read, and nothing left after it
}


int bestOfRounds(){
    int n;
    while(true){
            std::cout << "Best of how many rounds?\n";

            //Checks if int, > 0, and if odd.
            if (readInt(n) && n > 0 && n % 2 == 1) break;
            
            std::cout << "Please enter a positive odd number. \n";
            }
    return n;
}


rps::Move requestUserMove(){
    int n;
    while (true){
    std::cout << "\nChoose: Rock(0), Paper (1) or Scissors (2):\n";
    if (readInt(n) && n >= 0 && n <= 2) break; 
    
    //else invalid output
    std::cout << "Please enter any of the options given. \n";
    }
    //cast int into move (enum explicitly numbered)
    return  static_cast<rps::Move>(n);
}


int main(){
    std::cout << "Rock-Paper-Scissors game \n";

    //initialize match with rounds requested by user
    rps::Match match(bestOfRounds() / 2 + 1); //best of n -> n / 2 + 1 rounds to win
    
    
    //game loop
    while(!(match.isOver())){

        //request player move
        rps::Move player_move = requestUserMove();
        
        //Generate computer choice
        rps::Move computer_move = rps::randomMove(rng);

        // share choices
        std::cout << "\nYou chose:" << rps::ToString(player_move) << std::endl;
        std::cout << "Computer chose:" << rps::ToString(computer_move) << std::endl;

        //evaluate round (state updated in match object)
        rps::Outcome round_outcome = match.playRound(player_move, computer_move);
        
        //Print round results (pure terminal output, state is held in match object)
        switch (round_outcome)
        {
            case rps::Outcome::Win :
                std::cout << "You won this round\n";
                break;
            case rps::Outcome::Lose : 
                std::cout << "You lost this round\n";
                break;
            case rps::Outcome::Draw :
                std::cout << "This round was a draw\n";
                break;
        }


        //show current score
        std::cout << "\nCurrent score is:\n";
        std::cout << "Player wins: " << match.getPlayerWins() << std::endl;
        std::cout << "Computer wins: " << match.getComputerWins() << std::endl;
        std::cout << "Draws: " << match.getDraws() << std::endl;
        std::cout << "Rounds to win: " << match.getRoundsToWin() << '\n' << std::endl;
    }
    
    //game concluded. Print output and exit
    std::cout << "Game concluded. Winner is: \n " << (match.getPlayerWins() > match.getComputerWins() ? "Player" : "Computer") << std::endl;

    return 0;
    }