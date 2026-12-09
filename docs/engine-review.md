# Zeus Engine Review: Search, Evaluation, and Next Steps

Scope: `src/search.cpp`, `src/evaluate.cpp`, and the related headers. This is a static read of the code. Nothing was compiled or run, so every claim below is derived from reading the source.

---

## 1. Summary

| # | Finding | Severity | Location |
|---|---------|----------|----------|
| E1 | `ActivePieceEvaluation` returns `abs(white - black)`. It is never negative, so it rewards whichever side has more mobility *for White*. | **Critical** | `evaluate.cpp:74` |
| E2 | The only positional term is raw pseudo-legal move count. It has no piece-square tables, no development, centre, king-safety or pawn terms. | High | `evaluate.cpp` |
| S1 | There is no alpha-beta pruning, move ordering or quiescence search. The effective depth is low and the search is horizon-blind. | High | `search.cpp:116` |
| S2 | Ties are broken with `>=` / `<=`, so the *last generated* equal move wins. | Medium-High | `search.cpp:152` |
| S3 | The leaf (`depth == 1`) returns the static eval before checking for mate or stalemate. | Medium | `search.cpp:118` |
| S4 | There is no repetition, 50-move or draw handling. | Medium | n/a |
| S5 | `bestMove` stays `{INT_MIN,...}` if the root has no legal moves, and callers do not guard against it. | Low | `search.cpp:110` |
| P1 | Each leaf runs full move generation twice (`GET_EVAL`), and each interior node constructs a new `MOVE_GENERATOR`. | Perf | `evaluate.cpp:61` |

The first two items explain most of the "engine doesn't develop pieces" behaviour. S2 makes it worse. The minimax recursion itself is structurally correct (side to move, make/unmake pairing and mate scoring all look right). It is weak because of what it is fed, not because the recursion is broken.

---

## 2. Minimax review (`SEARCH::Minimax`)

### What is correct
- `isMax = CHESS->GET_TURN()` (White maximises). The score is from White's perspective, which is consistent with `MATERIAL_EVALUATION`.
- Every `MAKE_MOVE` is paired with an `UNMAKE_MOVE`, including the illegal-move branch.
- Legality is filtered after the move is made (king-left-in-check test), the standard pseudo-legal approach.
- Mate and stalemate are detected at interior nodes. The mate score is `±(100000 + depth)`. Because `depth` is larger nearer the root, the engine prefers faster mates and delays being mated. This is correct.
- Each recursion level has its own local `MOVE_GENERATOR GEN`, so the move buffer is not clobbered by children.

### Bugs and weaknesses

**S1. No alpha-beta, no ordering, no quiescence.**
The search is full-width minimax. The branching factor is about 30-35, so the work grows roughly as 35^depth. `FIND_BEST_MOVE(4)` searches 4 plies, and each leaf does two extra move generations, so there is little room for more depth. Alpha-beta with decent ordering reaches about 2x the depth in the same time. Without quiescence, the engine also evaluates positions in the middle of capture sequences. This is the horizon effect: it sees "I win a pawn" on the last ply and misses the recapture. That produces misjudged material and "weak" moves.

**S2. Tie-breaking by last-generated move.**
```cpp
if ((isMax) ? (score >= bestScore) : (score <= bestScore))   // search.cpp:152
```
`>=` means every equal-scoring move replaces the previous best, so the *last* move in generation order wins ties. `GENERATE_ALL` scans squares 21..98, which is A8 to H1.
- For White, the last pieces scanned are the back-rank and rank-2 pieces, so tied moves tend to be queen, rook or king moves, or h-pawn pushes.
- Knights on b1/g1 are scanned *earlier* and lose every tie.

Combined with E2 (almost everything evaluates equal at low depth), this is a plausible direct cause of "the knight never comes out". Use strict `>` / `<` at the root. Better, keep the first best and break ties with a positional score.

**S3. Leaf skips terminal detection.**
At `depth == 1` the function returns `GET_EVAL` immediately. A position that is checkmate or stalemate at the leaf is scored as a normal position. The engine can walk into a mate on the final ply, or miss that its own move mates, because mate is only discovered one ply later, at nodes it never expands. Check for "no legal moves" at the leaf, or at least check for the side to move being in check. Quiescence search with a stand-pat and a check test fixes this properly.

**S4. No draw handling.**
There is no threefold repetition, 50-move rule or insufficient-material detection. A winning engine will shuffle, and a losing engine cannot seek a repetition. Even a simple "this position already occurred in `HISTORY`, score 0" check helps.

**S5. Failure value at root.**
If the root has no legal moves, `bestMove` is returned as `{INT_MIN, INT_MIN, INT_MIN}`. `Zeus.cpp:183-186` passes it straight to `MAKE_MOVE`. Check for game-over before calling search, or return a sentinel the caller tests.

**S6. Minor.**
- `INT_MIN` / `INT_MAX` used as bounds are safe now, but they become dangerous once you add negation (negamax) or alpha-beta windows (`-INT_MIN` overflows). Use `±INF = 1'000'000`.
- `depth + 1` in `FIND_BEST_MOVE` with `depth == 1` as the leaf is confusing. Searching "4 plies" is really `depth = 5, leaf = 1`. Prefer a conventional `depth == 0` leaf.
- `isWhite`, `MINIMAX_ALPHABETA()` and `Minimax()` (public, no definition) in `search.h` are dead or unfinished stubs.

---

## 3. Evaluation review (`EVALUATE`)

### E1. `ActivePieceEvaluation` is sign-broken (critical)

```cpp
SCORE += (whiteSideScore > blackSideScore)
    ? whiteSideScore - blackSideScore
    : blackSideScore - whiteSideScore;       // evaluate.cpp:74
```
This is `|W - B|`, always >= 0. Since the total is added to a White-positive score:
- White has more mobility: +(W-B). Correct.
- Black has more mobility: **also +(B-W)**, which *helps White*.

In effect the engine rewards positions where Black is more mobile than White. When it plays Black, it is *penalised* for developing and rewarded for staying cramped. When it plays White, it is neutral to wrong depending on the line. **This single line is the most likely reason pieces don't come out.** It should be:

```cpp
return whiteSideScore - blackSideScore;
```

### E2. What the eval measures even when fixed

Mobility is a useful term but a poor *development* signal:
- It counts **pseudo-legal** moves, including moves into check.
- It treats all pieces alike. A rook shuffling a/h-file squares scores like a developing move, and a pawn push opens bishop and queen lines, so queen and bishop moves swamp knights (a knight is capped at 8 moves and usually has 2-3 early).
- The weight is flat (5 per move). One queen-out move (+about 10 mobility) can outweigh the whole benefit of developing a knight, which invites early queen sorties.
- `GENERATE_ALL(true, ...)` and `GENERATE_ALL(false, ...)` are called on the *global* generator, which is a side effect on shared state. It works today because the search uses its own local generators, but it is fragile.
- Castling rights are passed to generation, so castling moves inflate mobility.

### E3. Missing terms (why "reward activation" didn't work)
There is no direct notion of piece placement, so nothing says "a knight on f3 is better than on g1". The next section gives the standard fix.

---

## 4. How to implement a stronger evaluation (recommended order)

Do these in order and measure after each step (see section 6). Don't change several at once.

### Step 0. Fix the basics (30 minutes, biggest gain)
1. Change E1 to a signed `W - B`.
2. Change S2 to strict comparisons at the root (and prefer the first best move).
3. Add terminal detection at the leaf (S3).
4. Make all scores White-relative or all side-to-move-relative, consistently. Negamax is easier to extend.

### Step 1. Piece-Square Tables (PST), the real "activate your pieces" mechanism
Add a 64-entry table per piece type that gives a bonus or penalty by square, mirrored for Black. The classic "Simplified Evaluation Function" tables (Tomasz Michniewski, on the Chess Programming Wiki) are a good starting point. Example for knights, in centipawns (rank 8 at the top):

```
-50,-40,-30,-30,-30,-30,-40,-50,
-40,-20,  0,  0,  0,  0,-20,-40,
-30,  0, 10, 15, 15, 10,  0,-30,
-30,  5, 15, 20, 20, 15,  5,-30,
-30,  0, 15, 20, 20, 15,  0,-30,
-30,  5, 10, 15, 15, 10,  5,-30,
-40,-20,  0,  5,  5,  0,-20,-40,
-50,-40,-30,-30,-30,-30,-40,-50
```
This directly makes Nf3/Nc3 better than Ng1/Nb1, and rim knights worse. Likewise:
- Pawns: reward centre pawns (d/e) and advanced pawns, and punish unmoved d/e pawns.
- Bishops: reward long diagonals and penalise the back rank.
- Rooks: modest bonus for the 7th rank and open files.
- Queen: mild centralisation only, so it doesn't come out early.
- King: a middlegame table that rewards castled squares, and an endgame table that rewards the centre.

Your board is a 10x12 mailbox, so index with `sq64 = (pos - 21) - 2 * ((pos - 21) / 10)`, or build a 120-entry table. Mirror for Black with `63 - sq64`, or flip the rank.

### Step 2. Replace raw mobility with something targeted
Either remove it temporarily, or use it with these changes:
- Count **legal** (or at least non-self-blocked) moves, and use per-piece weights (for example knight/bishop 4 per square, rook 2, queen 1, and none for pawns or king).
- Count only **safe** squares, meaning squares not attacked by an enemy pawn.
- Compute it with a lightweight per-piece attack loop rather than running full `GENERATE_ALL` twice per leaf.

### Step 3. Explicit opening rules (cheap, effective)
These are small, deterministic bonuses and penalties for the opening phase (while the queens are on and the move number is low):
- Minor piece off its start square: **+10 to +15 each**.
- Unmoved minor pieces after move about 10: small penalty.
- Early queen move before minors develop: penalty.
- Moving the same piece twice in the opening: small penalty.
- Castled king: +30 or so. Lost castling rights without castling: small penalty.
- Centre pawns on e4/d4 (or e5/d5): bonus.
- Blocked d/e pawns (a piece in front of an unmoved centre pawn): penalty.

PSTs (Step 1) already cover most of this. Use these only for what the PST can't express (moved-twice, queen too early).

### Step 4. Pawn structure and king safety
- Doubled, isolated and backward pawns: -10 to -20 each.
- Passed pawns: bonus growing with rank (for example 10, 20, 35, 60, 100).
- Pawn shield in front of the castled king; penalty for an open file next to the king.
- Bishop pair: +30 to +50.
- Rook on an open or semi-open file: +10 to +20.

### Step 5. Game phase interpolation (tapered eval)
Compute a phase from the remaining non-pawn material (0 = endgame, 24 = opening), keep separate middlegame and endgame PSTs, and blend them:
`score = (mg * phase + eg * (24 - phase)) / 24`. The main payoff is king behaviour: hide it in the middlegame and centralise it in the endgame.

### Step 6. Search upgrades that multiply eval quality
An eval can only help as much as the search lets it. In rough priority order:
1. **Alpha-beta** (about 10x fewer nodes with ordering).
2. **Move ordering**: captures by MVV-LVA (most valuable victim, least valuable attacker), then promotions, then killer and history moves.
3. **Quiescence search** at the leaves: captures only, with stand-pat.
4. **Iterative deepening** (also gives a time-based search and a better ordering from the previous iteration).
5. **Transposition table** with Zobrist hashing.
6. Check extension, null-move pruning and late-move reductions, later.

### Step 7. Verify by testing, not by feel
- **Self-play / A-B matches:** old version vs new version, 100+ games with randomised openings, from a handful of FEN starting positions. Keep a change only if the score improves.
- **Tactical suites:** Win At Chess, or small mate-in-N and fork FENs. They catch search regressions quickly.
- **Perft:** run perft at depth 4-5 from the start position and Kiwipete. The search trusts the movegen and the legality test completely, so a perft mismatch means silent search errors.
- Log node counts and nodes per second so that performance regressions are visible.

---

## 5. Performance notes (they enable more depth, which means better moves)

- `GET_EVAL` generates moves for both sides at every leaf. A PST-based eval needs one 64-square pass and no move generation.
- A `MOVE_GENERATOR` is constructed per node. Allocate one move buffer per ply instead (`Move moves[MAX_PLY][256]`).
- Incrementally update the material and PST score in `MAKE_MOVE` / `UNMAKE_MOVE` instead of rescanning the board.
- Build in Release mode (`/O2`) for any strength testing. Debug-mode Visual Studio builds are 10-50x slower and will distort every depth comparison.

---

## 6. Suggested work plan

| Order | Task | Expected effect |
|-------|------|-----------------|
| 1 | Fix E1 (signed mobility), S2 (strict `>`), S3 (leaf mate check) | Removes active harm. Pieces stop being penalised for developing. |
| 2 | Piece-square tables | Knights and bishops develop, with centre control and a castled king. |
| 3 | Alpha-beta + MVV-LVA ordering | About 2x depth. |
| 4 | Quiescence search | Far fewer tactical blunders. |
| 5 | Replace mobility with weighted safe-square mobility | Better piece activity. |
| 6 | Pawn structure, king safety, tapered eval | Positional strength. |
| 7 | Iterative deepening and a transposition table | Time control and speed. |
| 8 | Draw detection (repetition and 50-move) | Convert wins, avoid shuffling. |

---

## 7. Caveats

- This review is based on reading the code, not on running it. The tie-break explanation for passive play (S2) rests on the generation order seen in `GENERATE_ALL`. Confirm it by logging the root move scores for a few early positions. If many moves print the same score, S2 is confirmed.
- I did not audit `movegen.cpp` or `board.cpp` for correctness beyond the parts the search calls. Perft is the right test for those.
- The suggested bonus sizes are conventional starting values. Tune them using self-play (step 7), not by intuition.
