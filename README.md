# Farkle

The game, [Farkle](https://en.wikipedia.org/wiki/Farkle)

## To-Do

- [x] Cross-platform engine
- [x] CLI version
- [ ] WASM version
- [ ] Embedded version
- [ ] SDL version
- [ ] Smart fridge version

## CLI Gameplay

```
================================================================================

Farkle (the game)

================================================================================

Enter player name, or press <Enter> to begin
>>> dom
Enter player name, or press <Enter> to begin
>>> not dom
Enter player name, or press <Enter> to begin
>>> 
Enter score cap e.g. 10000
>>> 400
Starting game with cap of 400

================================================================================

Turn 1, dom's turn
Press <Enter> to roll


================================================================================

Turn 1, dom rolled:

 [ 3 ] [ 3 ] [ 5 ] [ 5 ] [ 5 ] [ 6 ]
               ^     ^     ^        

Turn score: 500, Roll score: 500
3 dice left to roll

Enter R to roll or B to bank, then press <Enter>
>>> r

================================================================================

Turn 1, dom rolled:

 [ 1 ] [ 1 ] [ 2 ]
   ^     ^        

Turn score: 700, Roll score: 200
1 dice left to roll

Enter R to roll or B to bank, then press <Enter>
>>> b

================================================================================

Turn over

Turn 1, dom banked 700 for a total of 700

Scores:
Player 1: dom score: 700
Player 2: not dom score: 0
```
