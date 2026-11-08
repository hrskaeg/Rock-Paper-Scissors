





















### Writeup
After mapping each move to an int between 0-2, i wanted to capture the cyclical relationship between each of the moves: "rock < paper < scissors < rock ...". Since we are representing each move as an int between 0-2, we can add 1 to the user move, and modulo with 3 to wrap around to find the option that beats the user's move:
'(user_move + 1) % 3 == pc_move'
When this is true, the user has lost, and the computer won.
For the implementation in game.h, we reorder the terms, so we can evaluate with the unary operator:
'(pc_move - user_move + 3) % 3 == 1'
We add 3 to ensure resulting int is positive. If above is true computer wins.
However, this implementation requires a specific ordering of the move enum (0 must be beaten by 1, 1 by 2 etc.), but this is a fairly simple implementation detail.