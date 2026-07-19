# Zeus ⚡ 

Zeus is a custom-built, UCI-compatible chess engine developed from scratch in C/C++. 

Rather than chasing the hyper-optimized complexity of world-champion engines like Stockfish, Zeus was built with a singular, ruthless objective: to serve as a masterclass in bare-metal data structures and eventually defeat its creator in a tactical middlegame. 

Built using a "C with Classes" paradigm, the engine maintains clean architectural boundaries while enforcing strict, C-style manual memory management in its performance-critical search loops. 

### Core Architecture
* **Board Representation:** 120-square Mailbox array for ultra-fast off-board validation.
* **Search:** Minimax algorithm fortified with Alpha-Beta Pruning.
* **Evaluation:** Custom heuristics and Piece-Square Tables for sharp, aggressive positional awareness.
* **Protocol:** Fully integrates with standard GUI software (Arena, cutechess) via the Universal Chess Interface (UCI).

### The Objective
To build a machine that plays unforgiving, error-free tactical chess and consistently operates above a 1750+ Elo playing strength.