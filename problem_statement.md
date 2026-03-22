Bowling Score Calculator
========================

Bowling is a game where you roll a heavy ball down a long lane to knock down ten pins arranged in a triangular formation
at the end. The game has ten rounds, called frames, and in each frame you usually get up to two rolls to knock down as
many pins as possible, earning more points for knocking all ten down in one or two rolls, called a strike or a spare.

The rules of the game are described in many online resources, such as:

- <https://www.playerssports.net/page/bowling-rules>
- <https://www.hotbot.com/answers/how-does-bowling-scoring-work>

Your task is to write a bowling score calculator that runs as a command-line program. It should accept the bowling rolls
for a game from the user, e.g.:

```
8,/,5,4,9,0,X,X,5,/,5,3,6,3,9,/,9,/,X
```

and output the score, e.g.:

```
Frame |         1 |         2 |         3 |         4 |         5 |         6 |         7 |         8 |         9 |        10
------------------------------------------------------------------------------------------------------------------------------
      |   | 8 | / |   | 5 | 4 |   | 9 | 0 |   | X |   |   | X |   |   | 5 | / |   | 5 | 3 |   | 6 | 3 |   | 9 | / | 9 | / | X
------------------------------------------------------------------------------------------------------------------------------
Score |        15 |        24 |        33 |        58 |        78 |        93 |       101 |       110 |       129 |       149
```

Your program will be evaluated for correctness across a range of inputs, including the example above.

A good solution demonstrates:

1. Your ability to take a problem description and translate it into correct, working code.
2. Your ability to write unit tests that cover edge cases comprehensively.
3. Your ability to encode the build rules in a build script and provide a clear README explaining how to build and run
   the executable.
4. Your awareness of clean coding practices (thoughtful use of software design patterns will be considered a plus).
